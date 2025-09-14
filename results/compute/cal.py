import csv
from statistics import mean

def chunked(iterable, n):
    """Yield successive n-sized chunks from iterable."""
    for i in range(0, len(iterable), n):
        yield iterable[i:i + n]

filename = 'allpkts_50veh_kpis.csv'  # Replace with your file path

rows = []
with open(filename, 'r') as f:
    # Skip the first two lines
    next(f)
    next(f)
    reader = csv.reader(f)
    for row in reader:
        if len(row) < 5:
            continue
        try:
            values = [float(x.strip()) for x in row[:5]]
            rows.append(values)
        except ValueError:
            continue

chunk_size = 30

for idx, chunk in enumerate(chunked(rows, chunk_size), 1):
    if not chunk:
        continue
   print(f"\nChunk {idx} (lines {1 + (idx-1)*chunk_size + 2} to {min(idx*chunk_size + 2, len(rows)+2)}):")
   print("Lines in this chunk:")
   for line in chunk:
        print(line)
    col2 = [row[1] for row in chunk]
    col3 = [row[2] for row in chunk]
    col4 = [row[3] for row in chunk]
    col5 = [row[4] for row in chunk]
    print(f"  2nd value average: {mean(col2):.2f}")
    print(f"  3rd value average: {mean(col3):.2f}")
    print(f"  4th value average: {mean(col4):.2f}")
    print(f"  5th value average: {mean(col5):.2f}")
    print("-" * 40)

