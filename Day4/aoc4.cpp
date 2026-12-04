#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <array>

int puzzle(const std::string &input)
{
    const std::string colors = "roygbv";
    const size_t n = input.size();
    
    for (size_t period = 1; period <= n; period++)
    {
        std::vector<std::array<int, 6>> counts(period);

        // count which colors land in which slot
        for (size_t j = 0; j < n; j++)
        {
            size_t idx = colors.find(input[j]);
            if (idx == std::string::npos)
            {
                continue;
            }   
            counts[j % period][idx]++;
        }

        // every slot must contain at most one distinct color
        bool ok = true;
        for (size_t slot = 0; slot < period; slot++)
        {
            int distinct = 0;
            for (int c = 0; c < 6; c++)
            {
                if (counts[slot][c] > 0)
                    distinct++;
            }
            if (distinct > 1)
            {
                ok = false;
                break;
            }
        }

        if (ok)
        {
            return period;
        }
    }
    return 0;
}


int main(int argc, char *argv[])
{
	if (argc != 2) 
    {
		std::cerr << "usage: " << argv[0] << " <aoc4_input.txt>\n";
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
    // do the calculation for each line and combine the counts
    int count = 0;
    for(const auto &i: input)
    {
        count += puzzle(i);
    }
    std::cout << "Part 1: " << count << std::endl;

    // Part 2
    // combine all lines to one single line
    std::string combined;

    for (size_t i = 0; i < input.size(); i++)
    {
        combined += input[i];
    }
    std::cout << "Part 2: " << puzzle(combined) << std::endl;
    
	return 0;
}