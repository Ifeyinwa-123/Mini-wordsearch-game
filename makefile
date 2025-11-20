wordsearch: wordsearch.c board.c search.c output.c
	gcc -Wall -std=c99 wordsearch.c board.c search.c output.c -o wordsearch

clean:
	rm -f wordsearch
