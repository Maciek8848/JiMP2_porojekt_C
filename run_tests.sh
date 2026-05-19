#!/bin/bash

GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

echo "=================================================="
echo "          PROSTE TESTY AUTOMATYCZNE               "
echo "=================================================="


sprawdz_wynik() {
    local nazwa=$1
    local komenda=$2
    local oczekiwany_kod=$3

    echo -n "Uruchamiam: $nazwa -> "
    eval "$komenda" > /dev/null 2>&1
    local kod_wyjscia=$?

    if [ $kod_wyjscia -eq $oczekiwany_kod ]; then
        echo -e "${GREEN}ZALICZONY${NC}"
    else
        echo -e "${RED}OBLANY (Kod: $kod_wyjscia, oczekiwano: $oczekiwany_kod)${NC}"
    fi
}

sprawdz_wynik "Algorytm Fruchterman (Text)" "./graph -i input.txt -o wynik_fr.txt -a fr" 0
sprawdz_wynik "Algorytm Tutte (Binary)" "./graph -i input.txt -o wynik_tu_binary.txt -a tu -f binary" 0


sprawdz_wynik "Algorytm Fruchterman (Text) - Big Graph" "./graph -i input2.txt -o wynik_fr_big.txt -a fr" 0
sprawdz_wynik "Algorytm Tutte (Text) - Big Graph" "./graph -i input2.txt -o wynik_tu_big.txt -a tu" 0
echo -n "Uruchamiam: Test bledu algorytmu -> "
./graph_viz -i input2.txt.txt -o wynik_blad.txt -a nieznany > /dev/null 2>&1
if [ $? -ne 0 ]; then
    echo -e "${GREEN}ZALICZONY${NC}"
else
    echo -e "${RED}OBLANY (program nie zwrocil bledu)${NC}"
fi

echo "=================================================="