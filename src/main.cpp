#include "Graph.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

// ── Scale node coordinates (from map.txt) into screen space ──────────────────
sf::Vector2f scalePos(double x, double y, float winW, float winH) {
    const float marginX = 130.f, marginY = 90.f, bottomPad = 80.f;
    float sx = marginX + (float)(x / 18.0) * (winW - 2.f * marginX);
    float sy = marginY + (float)(y / 10.0) * (winH - marginY - bottomPad);
    return {sx, sy};
}

// ── Edge colour by road type ──────────────────────────────────────────────────
sf::Color roadColour(const std::string& type) {
    if (type == "highway") return sf::Color(0,   210, 255);   // cyan
    if (type == "main")    return sf::Color(255, 200,   0);   // gold
    return                        sf::Color(255, 110,  50);   // orange = local
}

int main() {
    const float WIN_W = 1050.f, WIN_H = 700.f;

    // ── Load graph ────────────────────────────────────────────────────────────
    Graph g;
    g.loadFromFile("data/map.txt");
    if (g.getNodeCount() == 0) {
        std::cout << "Failed to load map!\n";
        return 1;
    }

    const auto& nodes = g.getNodes();

    // Build screen positions from each node's stored x,y
    std::vector<sf::Vector2f> pos;
    for (const auto& n : nodes)
        pos.push_back(scalePos(n.x, n.y, WIN_W, WIN_H));

    // ── Window ────────────────────────────────────────────────────────────────
    sf::RenderWindow window(
        sf::VideoMode({(unsigned)WIN_W, (unsigned)WIN_H}),
        "Smart Route Planner  |  IGIS – CS250 DSA CEP");
    window.setFramerateLimit(60);

    sf::Font font;
    const bool hasFont = font.openFromFile("C:/Windows/Fonts/arial.ttf");

    // ── Interaction state ─────────────────────────────────────────────────────
    int srcNode  = -1, dstNode = -1;
    std::vector<int> pathNodes;
    double pathCost = 0.0;
    bool   pathFound = false;
    std::string statusMsg = "Click any node to set START";

    const float R = 20.f;   // node radius

    // ─────────────────────────────────────────────────────────────────────────
    while (window.isOpen()) {

        // ── Events ────────────────────────────────────────────────────────────
        while (auto ev = window.pollEvent()) {

            if (ev->is<sf::Event::Closed>())
                window.close();

            // Left-click → pick nodes
            if (const auto* mb = ev->getIf<sf::Event::MouseButtonPressed>()) {
                if (mb->button == sf::Mouse::Button::Left) {
                    float mx = (float)mb->position.x;
                    float my = (float)mb->position.y;

                    int hit = -1;
                    for (int i = 0; i < (int)pos.size(); ++i) {
                        float dx = mx - pos[i].x, dy = my - pos[i].y;
                        if (std::sqrt(dx*dx + dy*dy) <= R + 6.f) { hit = i; break; }
                    }

                    if (hit >= 0) {
                        if (srcNode == -1) {
                            // First pick → source
                            srcNode = hit;
                            dstNode = -1;
                            pathNodes.clear(); pathFound = false;
                            statusMsg = "START: " + nodes[hit].name +
                                        "  |  Now click a DESTINATION node";
                        } else if (dstNode == -1 && hit != srcNode) {
                            // Second pick → destination
                            dstNode = hit;
                            statusMsg = "START: " + nodes[srcNode].name +
                                        "  →  END: " + nodes[dstNode].name +
                                        "  |  Press [F] to find route  |  [R] to reset";
                        } else {
                            // Third click → restart selection
                            srcNode = hit;
                            dstNode = -1;
                            pathNodes.clear(); pathFound = false;
                            statusMsg = "START: " + nodes[hit].name +
                                        "  |  Now click a DESTINATION node";
                        }
                    }
                }
            }

            // Key press
            if (const auto* kp = ev->getIf<sf::Event::KeyPressed>()) {

                // F → Find route
                if (kp->code == sf::Keyboard::Key::F && srcNode >= 0 && dstNode >= 0) {
                    auto [path, cost] = g.dijkstra(srcNode, dstNode);
                    if (cost < 0.0) {
                        pathNodes.clear(); pathFound = false;
                        statusMsg = "⚠  No route found between " +
                                    nodes[srcNode].name + " and " +
                                    nodes[dstNode].name + "!  |  [R] Reset";
                    } else {
                        pathNodes = path;
                        pathCost  = cost;
                        pathFound = true;
                        std::ostringstream oss;
                        oss << "Route: " << g.getPathAsString(path)
                            << "  |  Total cost: "
                            << std::fixed << std::setprecision(2) << cost
                            << "  |  [R] Reset";
                        statusMsg = oss.str();
                    }
                }

                // R → Reset everything
                if (kp->code == sf::Keyboard::Key::R) {
                    srcNode = dstNode = -1;
                    pathNodes.clear(); pathFound = false;
                    statusMsg = "Click any node to set START";
                }
            }
        }

        // ── Draw ──────────────────────────────────────────────────────────────
        window.clear(sf::Color(12, 18, 35));   // deep navy

        const auto& adj = g.getAdjList();

        // ── Edges ─────────────────────────────────────────────────────────────
        for (int u = 0; u < (int)adj.size(); ++u) {
            for (const auto& e : adj[u]) {
                if (u >= e.to) continue;    // draw each edge once

                // Is this edge on the found path?
                bool onPath = false;
                if (pathFound) {
                    for (int k = 0; k + 1 < (int)pathNodes.size(); ++k) {
                        if ((pathNodes[k] == u && pathNodes[k+1] == e.to) ||
                            (pathNodes[k] == e.to && pathNodes[k+1] == u)) {
                            onPath = true; break;
                        }
                    }
                }

                sf::Color ec = onPath ? sf::Color(50, 255, 120)
                                      : sf::Color(roadColour(e.roadType).r,
                                                  roadColour(e.roadType).g,
                                                  roadColour(e.roadType).b, 130);

                sf::Vertex line[] = {
                    {pos[u],    ec},
                    {pos[e.to], ec}
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);

                // Distance label at edge midpoint
                if (hasFont) {
                    sf::Vector2f mid = {(pos[u].x + pos[e.to].x) / 2.f,
                                        (pos[u].y + pos[e.to].y) / 2.f};
                    std::ostringstream ws;
                    ws << std::fixed << std::setprecision(1) << e.distance << "km";
                    sf::Text wt(font, ws.str(), 11);
                    wt.setPosition({mid.x + 4.f, mid.y - 8.f});
                    wt.setFillColor(onPath ? sf::Color(160, 255, 160)
                                           : sf::Color(160, 160, 160, 180));
                    window.draw(wt);

                    // Traffic indicator (small t=x.x under the km label)
                    std::ostringstream ts;
                    ts << "t=" << std::fixed << std::setprecision(1) << e.traffic;
                    sf::Text tt(font, ts.str(), 10);
                    tt.setPosition({mid.x + 4.f, mid.y + 3.f});
                    tt.setFillColor(sf::Color(200, 120, 80, 180));
                    window.draw(tt);
                }
            }
        }

        // ── Nodes ─────────────────────────────────────────────────────────────
        for (int i = 0; i < (int)pos.size() && i < (int)nodes.size(); ++i) {

            // Choose fill colour
            sf::Color fill = sf::Color(40, 80, 200);             // default blue
            if (i == srcNode)  fill = sf::Color(40,  210,  80);  // green  = source
            else if (i == dstNode)  fill = sf::Color(220,  55,  55);  // red    = dest
            else if (pathFound && std::find(pathNodes.begin(), pathNodes.end(), i) != pathNodes.end())
                               fill = sf::Color(255, 190,  30);  // gold   = on-path

            // Glow halo
            sf::CircleShape halo(R + 7.f);
            halo.setOrigin({R + 7.f, R + 7.f});
            halo.setPosition(pos[i]);
            halo.setFillColor(sf::Color(fill.r, fill.g, fill.b, 55));
            window.draw(halo);

            // Circle
            sf::CircleShape circ(R);
            circ.setOrigin({R, R});
            circ.setPosition(pos[i]);
            circ.setFillColor(fill);
            circ.setOutlineThickness(2.f);
            circ.setOutlineColor(sf::Color(220, 220, 220));
            window.draw(circ);

            if (hasFont) {
                // Node index inside circle
                sf::Text idx(font, std::to_string(i), 12);
                idx.setOrigin({7.f, 8.f});
                idx.setPosition(pos[i]);
                idx.setFillColor(sf::Color::White);
                window.draw(idx);

                // Name label beside circle
                sf::Text lbl(font, nodes[i].name, 13);
                lbl.setPosition({pos[i].x + R + 5.f, pos[i].y - 10.f});
                lbl.setFillColor(sf::Color(220, 220, 220));
                window.draw(lbl);
            }
        }

        // ── HUD: title ────────────────────────────────────────────────────────
        if (hasFont) {
            sf::Text title(font, "Smart Route Planner  |  IGIS  CS-250 DSA CEP", 19);
            title.setPosition({12.f, 8.f});
            title.setFillColor(sf::Color(80, 200, 255));
            window.draw(title);

            // Legend
            sf::Text leg(font,
                "■ Highway [cyan]    ■ Main Road [gold]    ■ Local [orange]    "
                "● Green=Start   ● Red=End   ● Gold=Path", 12);
            leg.setPosition({12.f, 34.f});
            leg.setFillColor(sf::Color(160, 160, 160));
            window.draw(leg);

            // Key hints
            sf::Text keys(font, "[F] Find Route        [R] Reset Selection", 13);
            keys.setPosition({12.f, WIN_H - 58.f});
            keys.setFillColor(sf::Color(120, 160, 210));
            window.draw(keys);

            // Status bar
            sf::RectangleShape bar({WIN_W, 32.f});
            bar.setPosition({0.f, WIN_H - 32.f});
            bar.setFillColor(sf::Color(18, 38, 70));
            window.draw(bar);

            sf::Text status(font, statusMsg, 13);
            status.setPosition({12.f, WIN_H - 28.f});
            status.setFillColor(sf::Color(50, 240, 140));
            window.draw(status);
        }

        window.display();
    }

    return 0;
}