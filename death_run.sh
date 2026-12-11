#!/usr/bin/bash
rm -f exe_death && g++ -o exe_death death_battle.cpp -O2 -Wall && ./exe_death
