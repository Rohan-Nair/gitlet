build:
	g++ -Wall -Wextra -Wpedantic -std=c++20 main.cpp -o gitwork

tbuild:
	@/bin/bash -c 'TIMEFORMAT="Build took %3R seconds"; time g++ -Wall -Wextra -Wpedantic -std=c++20 main.cpp -o gitwork'

run:
	@./gitwork $(a) || true
