#!/usr/bin/env bash

bBLUE='\e[1;34m'

NC='\e[0m'

echo -e "${bBLUE}Rodando func17 ... ${NC}"

make val

valgrind -s --log-file="val_report.txt" --leak-check=full --show-leak-kinds=all --track-origins=yes ./programaTrab << EOF
17 order_pops.bin idPoPs order_conn.bin idPoPs
EOF
