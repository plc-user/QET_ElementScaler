/*
 * Copyright (c) 2026 plc-user
 *
 * It is NOT allowed to use this software or any of the
 * associated files as sample data for the purposes of
 * building machine learning models.
 *
 * Permission is hereby granted, free of charge, to any person
 * obtaining a copy of this software and associated documentation
 * files (the "Software"), to deal in the Software without
 * restriction, including without limitation the rights to use,
 * copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following
 * conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
 * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
 * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
 * OTHER DEALINGS IN THE SOFTWARE.
 */

// project-includes
#include "pugixml/pugixml.hpp"
#include "helpers.h"
#include "arc-merge.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <format>
#include <iostream>
#include <locale>
#include <map>
#include <numeric>
#include <string>
#include <vector>

namespace arcmerge {

// Toleranz für die Position (x, y)
constexpr double kPosTolerance = 0.115;
// Toleranz für die Größe (width, height)
constexpr double kSizeTolerance = 0.1055;
// Toleranz für Winkel (start, angle), in Grad
constexpr double kAngleTolerance = 0.51;
// Winkel werden im Bereich 0..360 Grad angegeben
constexpr double kFullCircle = 360.0;


struct Arc {
    pugi::xml_node node;
    double x{}, y{}, width{}, height{}, start{}, angle{};
    std::string uuid{};
    std::map<std::string, std::string> others;  // style, color, antialias, ...
};

struct Interval {
    double from;
    double to;
};


double centerX(const Arc& a) { return a.x + a.width / 2.0; }
double centerY(const Arc& a) { return a.y + a.height / 2.0; }

bool nearPos(double a, double b) {
    return std::abs(a - b) <= kPosTolerance;
}

bool nearSize(double a, double b) {
    return std::abs(a - b) <= kSizeTolerance;
}

bool nearAngle(double a, double b) {
    return std::abs(a - b) <= kAngleTolerance;
}


//
// --- Wert auf das nächste Vielfache von 0.5f runden --------------------------
//
double roundTo5(const double& x, int decimals=2) {
    // Die Eingabe überprüfen und korrigieren:
    decimals = std::min(6, std::max(1, decimals));
    // die letzte Stelle auf "5" runden:
    const double scale = std::pow(10.0, decimals);
    return std::round(x * scale / 5.0) * 5.0 / scale;
}

Arc readArc(pugi::xml_node node) {
    Arc a;
    a.node   = node;
    a.x      = roundTo5(node.attribute("x").as_double(), 2);
    a.y      = roundTo5(node.attribute("y").as_double(), 2);
    a.width  = roundTo5(node.attribute("width").as_double(), 2);
    a.height = roundTo5(node.attribute("height").as_double(), 2);
    a.start  = roundTo5(node.attribute("start").as_double(), 1);
    a.angle  = roundTo5(node.attribute("angle").as_double(), 1);
    a.uuid   = node.attribute("uuid").as_string(); // lesen wir nur, weil ansonsten alle Bögen unterschiedlich sind

    for (pugi::xml_attribute attr : node.attributes()) {
        const std::string name = attr.name();
        if (name == "x" || name == "y" || name == "width" || name == "height" ||
            name == "start" || name == "angle" || name == "uuid")
            continue;
        a.others.emplace(name, attr.value());
    }
    return a;
}

// Gleiche Position, gleiche Größe (mit Toleranz) und identische übrige Attribute (style, color, ...)
bool sameShape(const Arc& a, const Arc& b) {
    return nearPos(centerX(a), centerX(b)) &&
           nearPos(centerY(a), centerY(b)) &&
           nearSize(a.width, b.width)      &&
           nearSize(a.height, b.height)    &&
           a.others == b.others;
}

std::size_t findRoot(std::vector<std::size_t>& p, std::size_t i) {
    while (p[i] != i) {
        p[i] = p[p[i]];
        i = p[i];
    }
    return i;
}

double normalizeAngle(double v) {
    double r = std::fmod(v, kFullCircle);
    if (r < 0) r += kFullCircle;
    if (nearAngle(r, kFullCircle)) r = 0.0;  // 360 entspricht 0
    return r;
}

// Vereinigt die Winkelbereiche einer Gruppe (gleiche Ellipse).
std::vector<Interval> mergeAngles(const std::vector<const Arc*>& group) {
    std::vector<Interval> parts;

    for (const Arc* a : group) {
        double start = a->start;
        double len   = a->angle;
        if (len < 0) {  // negative Richtung in positive umrechnen
            start += len;
            len = -len;
        }
        if (len >= (kFullCircle - kAngleTolerance)) {
            parts.push_back({0.0, kFullCircle});
            continue;
        }
        const double s = normalizeAngle(start);
        const double e = s + len;
        if (e > kFullCircle) {  // Umbruch bei 360 aufteilen
            parts.push_back({s, kFullCircle});
            parts.push_back({0.0, e - kFullCircle});
        } else {
            parts.push_back({s, e});
        }
    }

    std::sort(parts.begin(), parts.end(),
              [](const Interval& l, const Interval& r) { return l.from < r.from; });

    // Überlappend oder berührend (Lücke <= Winkeltoleranz) vereinigen
    std::vector<Interval> merged;
    for (const Interval& iv : parts) {
        if (!merged.empty() && iv.from <= merged.back().to + kAngleTolerance) {
            merged.back().to = std::max(merged.back().to, iv.to);
        } else {
            merged.push_back(iv);
        }
    }

    // Bereich bei 0° und Bereich bei 360° über den Umbruch verbinden
    if (merged.size() > 1 && nearAngle(merged.front().from, 0.0) &&
        nearAngle(merged.back().to, kFullCircle)) {
        merged.front().from = merged.back().from - kFullCircle;
        merged.pop_back();
    }
    return merged;
}

void setString(pugi::xml_node node, const std::string name, const std::string text)
{
    // ein text-Attribut anhängen
    pugi::xml_attribute attr = node.attribute(name);
    if (!attr) attr = node.append_attribute(name);
    attr.set_value(text);
}

void setNumber(pugi::xml_node n, const std::string name, double v, size_t decimals) {
    // die Zahl als String formatieren
    decimals = std::max(decimals, (size_t)6);
    std::string nr = std::format("{:.{}f}", v, decimals);
    while (!nr.empty() && nr.back() == '0')
        nr.pop_back();
    if (!nr.empty() && nr.back() == '.')
        nr.pop_back();
    // und in den Node schreiben
    pugi::xml_attribute attr = n.attribute(name);
    if (!attr) attr = n.append_attribute(name);
    attr.set_value(nr);
}

// Schreibt einen Bogen bzw. eine Ellipse vollständig neu.
// Bei einem Vollkreis wird der Knotenname auf "ellipse" gesetzt und
// die Attribute "start" und "angle" werden weggelassen.
void writeShape(pugi::xml_node n, const Arc& src, double start, double angle,
                bool fullCircle)
{
    auto result = validateUUID("", true);
    std::string uuid  = "{" + result.uuid + "}";
    //node.append_attribute("uuid").set_value(uuid);

    while (pugi::xml_attribute a = n.first_attribute()) {
        n.remove_attribute(a);
    }

    if (fullCircle) {
        n.set_name("ellipse");
    } else {
        n.set_name("arc");
    }

    setNumber(n, "x", src.x, 2);
    setNumber(n, "y", src.y, 2);
    setNumber(n, "width", src.width, 2);
    setNumber(n, "height", src.height, 2);
    setString(n, "uuid", uuid);

    if (!fullCircle) {
        setNumber(n, "start", start, 1);
        setNumber(n, "angle", angle, 1);
    }

    for (const auto& [name, value] : src.others) {
        n.append_attribute(name.c_str()) = value.c_str();
    }
}


// Führt Bögen im Dokument zusammen. Vollkreise werden als "ellipse"
// geschrieben. Liefert die Anzahl der ersetzten Originalbögen.
std::size_t mergeArcs(pugi::xml_node& doc) {
    std::vector<Arc> arcs;
    for (pugi::xpath_node xn : doc.select_nodes("//arc")) {
        arcs.push_back(readArc(xn.node()));
    }

    const std::size_t n = arcs.size();
    std::vector<std::size_t> parent(n);
    std::iota(parent.begin(), parent.end(), std::size_t{0});

    // Paarweiser Vergleich, da die Toleranz nicht transitiv ist
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            if (sameShape(arcs[i], arcs[j])) {
                parent[findRoot(parent, j)] = findRoot(parent, i);
            }
        }
    }

    std::map<std::size_t, std::vector<const Arc*>> groups;
    for (std::size_t i = 0; i < n; ++i) {
        groups[findRoot(parent, i)].push_back(&arcs[i]);
    }

    std::size_t replaced = 0;
    for (auto& [root, group] : groups) {
        (void)root;
        if (group.size() < 2) continue;

        const Arc& base                   = *group.front();
        const std::vector<Interval> parts = mergeAngles(group);
        pugi::xml_node parentNode         = base.node.parent();
        pugi::xml_node last               = base.node;

        // Neue Knoten nach dem letzten Originalbogen der Gruppe anlegen
        for (const Arc* original : group) {
            if (original->node.parent() == parentNode) {
                last = original->node;
            }
        }

        std::vector<pugi::xml_node> created;
        for (const Interval& part : parts) {
            const double span = part.to - part.from;
            const bool isFullCircle = span >= (kFullCircle - kAngleTolerance);

            pugi::xml_node target = parentNode.insert_child_after(pugi::node_element, last);
            writeShape(target, base,
                       normalizeAngle(part.from), span, isFullCircle);
            created.push_back(target);
            last = target;
        }

        // Alle Originalbögen der Gruppe entfernen
        for (const Arc* original : group) {
            parentNode.remove_child(original->node);
            ++replaced;
        }
    }
    return replaced;
}

}  // namespace arcmerge
