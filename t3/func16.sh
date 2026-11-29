#!/usr/bin/env bash

bBLUE='\e[1;34m'

NC='\e[0m'

echo -e "${bBLUE}Rodando func16 ... ${NC}"

make

./programaTrab << EOF
16 order_pops.bin idPoPs order_conn.bin idPoPs
EOF
