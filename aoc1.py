import numpy as np

# Reading the input file
with open('aoc_input.txt', 'r') as file:
    a = [int(line.strip()) for line in file]

# Part 1
# Creating a numpy array from the list
np_arry = np.array(a)
# Counting the unique values
unique_values, counts = np.unique(np_arry, return_counts=True)

print(max(counts))

res_list = []
for value, count in zip(unique_values, counts):
    if count >= 6:
        print(f"Value: {value}, Count: {count}")
        res_list.append(value)

# multiplying the values in the list
result = np.prod(res_list)

# Output of the result for Part 1
print(result)

# Second Part
print(min(counts))

res2_list = []
for value, count in zip(unique_values, counts):
    if count <= 2:
        print(f"Value: {value}, Count: {count}")
        res2_list.append(value)

# multiplying the values in the list
result = np.prod(res2_list)
# Output the result for Part 2
print(result)