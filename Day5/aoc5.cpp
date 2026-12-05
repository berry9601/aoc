#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <array>
#include<bits/stdc++.h>
#include <sstream>

int deztoOctal(int n)
{
    if (n == 0)
    {
        return n;
    }

    int octal = 0, remainder, i = 1;

    // Loop runs until the number becomes 0
    while (n != 0) {
        remainder = n % 8;        // Get remainder
        octal += remainder * i;         // Building octal number
        n /= 8;                   // Reducing the number
        i *= 10;                        // Increasing place value
    }
    return octal;
    
}

std::vector<std::string> extractInt(std::string str)
{
    
    std::vector<std::string> ans;
    
    // Regex pattern to find one or more digits
    std::regex pattern("\\d+");
    
    // Iterator to find matches
    std::smatch matches;
    
    std::string temp = str;
    
    // Search for pattern in the string
    while(std::regex_search(temp, matches, pattern)) 
    {
        // Add the found integer to result
        ans.push_back(matches[0]);
        
        // Continue searching in remaining string
        temp = matches.suffix();
    }
    
    return ans;
}

int replaceDigit(int x, int a, int b)
{
    std::string s, str;
    s=std::to_string(x);

    for(int i=0; i<s.length(); i++)
    {
        if(int(s[i]-'0')==a)
        {
            str += std::to_string(b);
        }
        else
        {
            str += s[i];
        }
    }
    return stoi(str);
}

// applies ONE button to the current display value
size_t applyButton(size_t display, const std::string &tok, bool part2 = false)
{
    size_t new_value = 0;

    if (tok == "[bksp]")
    {
        new_value = display / 10;
    }
    else if (tok == "[oct]")
    {
        new_value = deztoOctal(display);
    }
    else if (tok.find('/') != std::string::npos)
    {
        ///std::cout << "/ "<< extractInt(tok).at(0) << " " << display << std::endl;
        int n = std::stoi(extractInt(tok).at(0));
        new_value = (n != 0) ? display / n : display;   // guard against [/0]
    }
    else if (tok.find('*') != std::string::npos)
    {
        //std::cout << "* " << extractInt(tok).at(0) << " " << display << std::endl;
        new_value = display * std::stoi(extractInt(tok).at(0));
    }
    else if (tok.find("->") != std::string::npos)
    {
        //std::cout << extractInt(tok).at(0) <<" -> "<< extractInt(tok).at(1) << " " << display << std::endl;
        int a = std::stoi(extractInt(tok).at(0));
        int b = std::stoi(extractInt(tok).at(1));
        new_value = replaceDigit(display, a, b);
    }
    else
    {
        // plain digit button: append
        //std::cout << "append: " << display << std::endl;
        new_value = display * 10 + std::stoi(extractInt(tok).at(0));
    }

    if (!part2)
    {
        return new_value;
    }

    // if value exeeds 10k we return the old value;
    return (new_value < 10000) ? new_value : display;
}

int puzzle(const std::string &input, bool part2 = false)
{
    // split the button list
    std::vector<std::string> buttons;
    std::stringstream ss(input);
    std::string s;
    while (std::getline(ss, s, ' '))
        buttons.push_back(s);

    if(!part2)
    {
        std::set<size_t> reachable = {0};   // 0 presses -> the display shows 0
        std::set<size_t> frontier = {0};    // values reached after exactly k presses

        for (int step = 0; step < 3; step++)
        {
            std::set<size_t> next;
            for (size_t value : frontier)
                for (const std::string &b : buttons)
                    next.insert(applyButton(value, b));

            reachable.insert(next.begin(), next.end());
            frontier = next;
        }
        int sum = 0;
        for (size_t v : reachable)
        {
            sum += v;
            //std::cout << v << " ";
        }
        return sum;
    }
    else
    {
        std::unordered_set<int> values = {0};
        std::stack<int> stack;
        stack.push(0);

        while (!stack.empty()) 
        {
            int current = stack.top();
            stack.pop();

            for (const std::string &b : buttons)
            {
                int next = applyButton(current, b,true);
                if (values.insert(next).second)
                {
                    // only add if
                    stack.push(next);
                }
            }
        }
        int sum = 0;
        for (size_t v : values)
        {
            sum += v;
            //std::cout << v << " ";
        }
        return sum;
    }
    return 0;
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
    int result = puzzle(input[0]);
    std::cout << "count: " << result << std::endl;
    
    // Part 2
    int result2 = puzzle(input[0],true);
    std::cout << "count: " << result2 << std::endl;
    
	return 0;
}