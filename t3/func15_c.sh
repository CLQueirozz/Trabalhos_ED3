#!/usr/bin/env bash

bBLUE='\e[1;34m'

NC='\e[0m'

echo -e "${bBLUE}Rodando func15 para conn ... ${NC}"

make

OUTPUT=$(./programaTrab << EOF
15 conn.bin 1 order_conn.bin 2
1 idPoPs
2 idPoPsConectado
EOF
)
