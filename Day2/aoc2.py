import numpy as np

# Reading the input file
with open('aoc2_input.txt', 'r') as file: #aoc2_input.txt
    a = [line.strip('\n') for line in file]

# Part 1
# Find pattern in the input
pattern = 'roygbv'
count = 0
start = 'r'
for letter in a[0]:
    while True:
        #print(f"letter: {letter}, start: {start}, count: {count}")
        count += 1
        start = pattern[count%6]
        if start == letter: 
            break

# Result
print(count)
# Part 2
# Create new string with the counts of each letter in the input 
# letters are arranged using the distance values
# r = 6 v = 5 b = 4 g = 3 y = 2 o = 1
s = ""
s += "r" * a[0].count("r")
s += "v" * a[0].count("v")
s += "b" * a[0].count("b")
s += "g" * a[0].count("g")
s += "y" * a[0].count("y")
s += "o" * a[0].count("o")

#print(s)
pattern = 'roygbv'
count = 0
start = 'r'
for letter in s:
    while True:
        #print(f"letter: {letter}, start: {start}, count: {count}")
        count += 1
        start = pattern[count%6]
        if start == letter: 
            break
print(count)