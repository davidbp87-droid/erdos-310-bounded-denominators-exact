#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o code/compute_b code/compute_b.c
echo "N,alpha_num,alpha_den,m,B,witness_A" > data/b_table.csv
for N in $(seq 1 28); do nice -n 10 ./code/compute_b "$N" >> data/b_table.csv; done
cat data/b_table.csv
nice -n 10 python3 code/verify_b.py
