#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <climits>
#include <vector>
#include <array>
#include<bits/stdc++.h>
#include <sstream>
#include <cmath>
// part 2 code inspired by github user: CYX22222003

void parseLine(const std::string &line, int &id, std::vector<int> &neighbors)
{
    size_t dash = line.find('-');
    id = std::stoi(line.substr(0, dash));

    std::stringstream ss(line.substr(dash + 1));
    std::string token;
    while (std::getline(ss, token, ','))
    {
        neighbors.push_back(std::stoi(token));
    }
}

class Graph
{
private:
    std::unordered_map<int, std::set<int>> graph;
    std::vector<std::vector<int>> grid2d;

public:
    void addEdge(int a, int b)
    {
        graph[a].insert(b);
        graph[b].insert(a);
    }
    std::vector<std::vector<int>> buildGrid()
    {
        int n = sqrt(graph.size());
        grid2d.assign(n,std::vector<int>(n,0));
        std::unordered_set<int> placed;
        std::vector<int> corners;
        for (const auto &[node, neighbors] : graph)
        {
            if (neighbors.size() == 2)
            {
                corners.push_back(node);
            }
        }
        if (corners.size() != 4)
        std::cout << "Expected exactly 4 corners" << std::endl;

        grid2d[0][0] = corners[0];
        placed.insert(corners[0]);

        auto fill_edge = [&](int r, int c, int dr, int dc, int steps)
        {
            for (int i = 1; i <= steps; i++)
            {
                int curr = grid2d[r][c];

                // Boundary nodes have degree 3, corners have degree 2
                int degree = (i == n - 1) ? 2 : 3;

                bool found = false;

                for (int next : graph.at(curr))
                {
                    if (placed.count(next))
                    {
                        continue;
                    }

                    if (graph.at(next).size() != degree)
                    {
                        continue;
                    }

                    r += dr;
                    c += dc;

                    grid2d[r][c] = next;
                    placed.insert(next);

                    found = true;
                    break;
                }

                if (!found)
                {
                    std::cout << "Cannot construct boundary" << std::endl;
                }
            }
        };
        fill_edge(0, 0, 0, 1, n - 1);          // Top
        fill_edge(0, n - 1, 1, 0, n - 1);      // Right
        fill_edge(n - 1, n - 1, 0, -1, n - 1); // Bottom
        fill_edge(n - 1, 0, -1, 0, n - 2);     // Left

        for (int r = 1; r < n - 1; r++)
        {
            for (int c = 1; c < n - 1; c++)
            {
                int top = grid2d[r - 1][c];
                int left = grid2d[r][c - 1];

                bool found = false;

                for (int node : graph.at(top))
                {
                    if (placed.count(node))
                    {
                        continue;
                    }

                    if (graph.at(left).count(node))
                    {
                        grid2d[r][c] = node;
                        placed.insert(node);

                        found = true;
                        break;
                    }
                }

                if (!found)
                {
                    std::cout << "Cannot construct interior" << std::endl;
                }
            }
        }
        return grid2d;
    }

    void rotateGrid(std::vector<std::vector<int>> &grid)
    {
        int n = grid.size();
        std::vector<std::vector<int>> rotated(n, std::vector<int>(n));

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < n; c++)
            {
                rotated[c][n - 1 - r] = grid[r][c];
            }
        }   
            
        grid = std::move(rotated);
    }

    // Flip vertically (swap top and bottom)
    void flipGrid(std::vector<std::vector<int>> &grid)
    {
        reverse(grid.begin(), grid.end());
    }

    void printGrid(const std::vector<std::vector<int>> &grid)
    {
        for (const auto &row : grid)
        {
            for (int node : row)
            {
                std::cout << std::setw(5) << node;
            }
            std::cout << '\n';
        }
    }

    std::pair<int, int> findPosition(const std::vector<std::vector<int>> &grid, int node)
    {
        int n = grid.size();

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < n; c++)
            {
                if (grid[r][c] == node)
                {
                    return {r, c};
                }
            }
        }
            
        std::cout <<"Vertex not found" << std::endl;
    }

    // Check relative displacements between reference vertices
    bool checkOritentation(const std::vector<std::vector<int>> &grid, const std::unordered_map<int, std::pair<int,int>> &cons)
    {
        const auto &[ref, ref_pos] = *cons.begin();

        auto [x0, y0] = findPosition(grid, ref);
        auto [ax0, ay0] = ref_pos;

        for (const auto &[node, pos] : cons)
        {
            auto [x, y] = findPosition(grid, node);
            auto [ax, ay] = pos;

            if (x - x0 != ax - ax0 || y - y0 != ay - ay0)
            {
                return false;
            }    
        }
        return true;
    }

    // Fill actual coordinates using any reference vertex
    std::unordered_map<int, std::pair<int,int>> fillGrid(const std::vector<std::vector<int>> &grid, const std::unordered_map<int, std::pair<int,int>> &cons)
    {
        int n = grid.size();
        std::unordered_map<int, std::pair<int,int>> coords;

        const auto &[ref, ref_pos] = *cons.begin();

        auto [r0, c0] = findPosition(grid, ref);
        auto [x0, y0] = ref_pos;

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < n; c++)
            {
                coords[grid[r][c]] = { x0 + r - r0, y0 + c - c0};
            }
        } 
        return coords;
    }

    std::unordered_map<int, std::pair<int,int>> mapPoints(std::vector<std::vector<int>> grid, const std::unordered_map<int, std::pair<int,int>> &cons)
    {
        if (cons.empty())
            std::cout << "At least one reference is required" << std::endl;

        int n = grid.size();

        // Try all 8 orientations
        for (int f = 0; f < 2; f++)
        {
            for (int rot = 0; rot < 4; rot++)
            {
                if (checkOritentation(grid, cons)) // check the relative position of the cordinates meet the actual cordinates
                {
                    return fillGrid(grid, cons); // fill the grid, since the orientation is correct, start from any member of cons with known actual coordinates
                }

                rotateGrid(grid);
            }

            flipGrid(grid);
        }

        std::cout << "No consistent coordinate mapping found" << std::endl;
    }

    // Longest shortest-path distance from start to any other node
    int eccentricity(int start) const
    {
        std::unordered_map<int, int> dist;
        std::queue<int> q;
        dist[start] = 0;
        q.push(start);
        int maxDist = 0;

        while (!q.empty())
        {
            int cur = q.front();
            q.pop();
            for (int next : graph.at(cur))
            {
                if (dist.count(next))
                {
                    continue;
                }
                dist[next] = dist[cur] + 1;
                maxDist = std::max(maxDist, dist[next]);
                q.push(next);
            }
        }
        return maxDist;
    }

    int findCenter() const
    {
        int best = -1, bestEcc = INT_MAX;
        for (const auto &[id, _] : graph)
        {
            int ecc = eccentricity(id);
            if (ecc < bestEcc)
            {
                bestEcc = ecc;
                best = id;
            }
        }
        return best;
    }
};

int puzzle(const std::vector<std::string> &input)
{
    Graph g;
    for (const auto &line : input)
    {
        if (line.empty())
        {
            continue;
        }
        int id;
        std::vector<int> neighbors;
        parseLine(line, id, neighbors);
        for (int n : neighbors)
        {
            g.addEdge(id, n);
        }
    }
    return g.findCenter();
}

std::pair<int,int> puzzle2(const std::vector<std::string> &input)
{
    Graph g;
    for (const auto &line : input)
    {
        if (line.empty())
        {
            continue;
        }
        int id;
        std::vector<int> neighbors;
        parseLine(line, id, neighbors);
        for (int n : neighbors)
        {
            g.addEdge(id, n);
        }
    }
    
    std::vector<std::vector<int>> test = g.buildGrid();
    
    std::unordered_map<int, std::pair<int,int>> actual_cord = g.mapPoints(test, {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}});
    
    std::pair<int,int> result;
    result.first = actual_cord.at(2026).first;
    result.second = actual_cord.at(2026).second;
    return result;
}

int main(int argc, char *argv[])
{
	if (argc != 2) 
    {
		std::cerr << "usage: " << argv[0] << " <aoc5_input.txt>\n";
		return 1;
	}
	std::ifstream fp(argv[1], std::ios::in);
	std::vector<std::string> input;
    
    // read file line by line
	std::string temp;
    while (getline(fp, temp))
    {
        // remove Windows line endings
        if (!temp.empty() && temp.back() == '\r')
        {
            temp.pop_back();
        }
        
		input.emplace_back(temp);
    }
    
    // Part 1 
    int result = puzzle(input);
    std::cout << "count: " << result << std::endl;
    
    // Part 2
    
    std::pair<int,int> result2 = puzzle2(input);
    std::cout << "row: " << result2.first << " col: " << result2.second << std::endl;
    
	return 0;
}