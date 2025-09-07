build:
	g++ -Wall -Wextra -Wpedantic -std=c++20 main.cpp -o gitlet

tbuild:
	@/bin/bash -c 'TIMEFORMAT="Build took %3R seconds"; time g++ -Wall -Wextra -Wpedantic -std=c++20 main.cpp -o gitlet'

run:
	@./gitlet $(a) || true
