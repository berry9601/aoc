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

struct Between { std::string mid, a, b; };
struct Offset  { std::string name, ref; int dx, dy; };
using Coord = std::pair<int, int>;

std::vector<std::string> split(std::string s, const std::string& delimiter) 
{
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);
    
    return tokens;
}


// code restructured by claude
bool parseLine(const std::string &line, std::vector<Offset> &offsets, std::vector<Between> &betweens, std::unordered_map<std::string, Coord> &pos)
{
    auto t = split(line, " ");
    if (t.size() < 4 || t[1] != "is")
        return false;

    if (t.size() == 4 && t[2] == "at")
    {
        auto xy = split(t[3], ",");
        if (xy.size() != 2) return false;
        pos[t[0]] = {std::stoi(xy[0]), std::stoi(xy[1])};
        return true;
    }

    if (t.size() == 6 && t[2] == "between" && t[4] == "and")
    {
        betweens.push_back({t[0], t[3], t[5]});
        return true;
    }

    if (t.size() == 5 && t[3] == "from")
    {
        auto xy = split(t[2], ",");
        if (xy.size() != 2) return false;
        offsets.push_back({t[0], t[4], std::stoi(xy[0]), std::stoi(xy[1])});
        return true;
    }

    return false;
}

void propagate(const std::vector<Offset> &offsets, const std::vector<Between> &betweens, std::unordered_map<std::string, Coord> &pos)
{
    bool changed = true;
    while (changed)
    {
        changed = false;

        for (const auto &o : offsets)
        {
            auto n = pos.find(o.name);
            auto r = pos.find(o.ref);
            if (r != pos.end() && n == pos.end())
            {
                pos[o.name] = {r->second.first + o.dx, r->second.second + o.dy};
                changed = true;
            }
            else if (n != pos.end() && r == pos.end())
            {
                pos[o.ref] = {n->second.first - o.dx, n->second.second - o.dy};
                changed = true;
            }
        }

        for (const auto &b : betweens)
        {
            auto m = pos.find(b.mid);
            auto a = pos.find(b.a);
            auto c = pos.find(b.b);
            bool hm = m != pos.end(), ha = a != pos.end(), hc = c != pos.end();

            if (ha && hc && !hm)
            {
                pos[b.mid] = {(a->second.first + c->second.first) / 2,
                              (a->second.second + c->second.second) / 2};
                changed = true;
            }
            else if (hm && ha && !hc)
            {
                pos[b.b] = {2 * m->second.first - a->second.first,
                            2 * m->second.second - a->second.second};
                changed = true;
            }
            else if (hm && hc && !ha)
            {
                pos[b.a] = {2 * m->second.first - c->second.first,
                            2 * m->second.second - c->second.second};
                changed = true;
            }
        }
    }
}

std::pair<int,int> puzzle(const std::vector<std::string> &input)
{
    std::vector<Offset> offsets;
    std::vector<Between> betweens;
    std::unordered_map<std::string, Coord> points;
    std::pair<int,int> result = {0,0};
    
    for (const auto &line : input)
    {
        if (line.empty())
        {
            continue;
        }
        if (!parseLine(line, offsets, betweens, points))
        {
            std::cerr << "Could not parse: " << line << "\n";
        }
    }

    for (const auto &line : input)
    if (!line.empty() && !parseLine(line, offsets, betweens, points))
        std::cerr << "Could not parse: " << line << "\n";

    propagate(offsets, betweens, points);

    auto it = points.find("SHOVEL");
    if (it != points.end())
    {
        //std::cout << it->second.first << "," << it->second.second << "\n";
        
        result.first = it->second.first;
        result.second = it->second.second;
    }
    else
    {
        std::cout << "not solved\n";

    }
    
    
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
    std::pair<int,int> result = puzzle(input);
    std::cout << "x: " << result.first << " y: " << result.second << std::endl;
    
    // Part 2
    
    //std::pair<int,int> result2 = puzzle2(input);
    //std::cout << "row: " << result2.first << " col: " << result2.second << std::endl;
    
	return 0;
}