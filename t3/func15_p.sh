#!/usr/bin/env bash

bBLUE='\e[1;34m'

NC='\e[0m'

echo -e "${bBLUE}Rodando func15 para pops ... ${NC}"

make

OUTPUT=$(./programaTrab << EOF
15 pops.bin 2 order_pops.bin 1
1 idPoPs
EOF
)
