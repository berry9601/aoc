#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int puzzle(std::vector<std::string> & input, bool part2)
{
    std::vector<std::pair<int, int>> points;
    const size_t rows = input.size();
    const size_t cols = input[0].size();
    std::vector<int> is_tree(rows * cols, 0);
    
    // store the coordinates of the trees # in the points vector and in the array
    for(size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            if(input[i][j] == '#')
            {
                points.emplace_back(i, j);
                // store tree pos in array
                is_tree[i * cols + j] = 1;
            }
        }
    }    
        
    // a ------- b
    // |         |
    // d ------- c
    int count = 0;
    // iterate over the coordinates of trees
    for (size_t i = 0; i < points.size(); i++)
    {
        for (size_t j = 0; j < points.size(); j++)
        {
            // get two points from the vector
            const auto &a = points[i];
            const auto &b = points[j];
            // variables for the bottom points
            int c_pos = 0, d_pos = 0;
            // part 2 code
            if (part2)
            {
                // first == y second == x
                // dont use same cells
                if( i == j)
                {
                    continue;
                }
                int dy = b.first - a.first;
                int dx = b.second - a.second;
                int c_col = b.second + dy;
                int c_row = b.first - dx;
                int d_col = a.second + dy;
                int d_row = a.first - dx;
                if(c_col < 0 || c_col >= (int) cols ||  c_row < 0 || c_row >= (int)rows || d_row < 0 || d_row >= (int) rows || d_col < 0 || d_col >= (int) cols)
                {
                    continue;
                }
                c_pos = c_row * cols + c_col;
                d_pos = d_row * cols + d_col;
            }
            else
            {
                // top row, a must be left of b
                if( a.first != b.first || a.second >= b.second)
                {
                    continue;
                }
                // bottom row
                size_t row2 = a.first + b.second - a.second;
                if (row2 >= rows)
                {
                    continue;
                }
                c_pos = row2 * cols + a.second; // bottom-left corner
                d_pos = row2 * cols + b.second; // bottom-right corner
            }
            
            // check if c and d are trees
            if (is_tree[c_pos] && is_tree[d_pos])
            {
                count++;
            }
        }
    }

    if(part2)
    {
        return count /4;
    }
    else
    {
        return count;
    }
}

int main(int argc, char *argv[])
{
	if (argc != 2) 
    {
		std::cerr << "usage: " << argv[0] << " <aoc3_input.txt>\n";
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
        
	std::cout << "Result for Part 1: " << puzzle(input, false) << std::endl;
    std::cout << "Result for Part 2: " << puzzle(input, true) << std::endl;
	return 0;
}