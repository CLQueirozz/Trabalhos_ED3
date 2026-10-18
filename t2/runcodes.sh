#!/usr/bin/env bash

bGREEN='\e[1;32m'
bCYAN='\e[1;36m'
bBLUE='\e[1;34m'
bPURPLE='\e[1;35m'

NC='\e[0m'

date_signature=$(date +%M%S)

zip_name="ED3_${date_signature}.zip"

zip -rq $zip_name apps/ include/ src_func/ src_utils/ Makefile

echo -e "${bBLUE}.zip gerado: ${bGREEN}${zip_name} ${NC}"
echo