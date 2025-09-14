import csv

filename = 'data.txt'  # Change to your filename

col2, col3, col4, col5 = [], [], [], []

with open(filename, 'r') as f:
    reader = csv.reader(f)
    for row in reader:
        if len(row) < 5:
            continue
        try:
            col2.append(float(row[1]))
            col3.append(float(row[2]))
            col4.append(float(row[3]))
            col5.append(float(row[4]))
        except ValueError:
            continue

def avg(lst):
    return sum(lst) / len(lst) if lst else 0

print(f"2nd value (ACT_ms) average: {avg(col2):.2f}")
print(f"3rd value (AET_ms) average: {avg(col3):.2f}")
print(f"4th value (ACOT_ms) average: {avg(col4):.2f}")
print(f"5th value (TCR) average: {avg(col5):.2f}")
