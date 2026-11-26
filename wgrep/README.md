<!--WGREP == grep command implementation-->

- grep returns 
	- 0 => if at least one line matches
	- 1 => if none matches
	- 2 => on error

### COMMANDS USED:
- fopen(pathname, mode) => opening the file
	- pathname => file wanting to open path
	- mode => read(r), write(w) etc.
	- RETURNS => FILE pointer, or NULL if error occurs while opening file
	- for more details:- `man fopen`

- fgets(buffer, sizeof(buffer), stream) => to read the data from the FILE pointer and storing it into buffer
	- buffer => storing the file info from stream
	- sizeof(buffer) => size(as the name suggests...hehe)
	- stream => the file place to read the data from
	- RETURN => pointer to buffer, NULL if error occurs or end-of-file(EOF) occurs
	- for more details:- `man fgets`

- strstr(haystack, needle) => to find the substring(needle) in the word(haystack)
	- haystack => is the line/para
	- needle => is the word to look for in the line/para(substring)
	- RETURN => first occurence position of needle in the haystack.
	- for more details:- `man strstr`

- fclose(fp) => to close the opened file(flushing the stream)
	- fp => file pointer, returned using fopen()
	- uses fflush() under the hooD
	- RETURN => 0 success, EOF or errno for error
	- for more details:- `man fclose`

- getline(lineptr, size, stream) => to get the data from the terminal
	- reads the entire line from the stream, storing the address into lineptr
	- RETURN => no. of characters read from the stream
	- for more details:- `man getline`

## TO RUN THE CODE:
- `gcc -o wgrep wgrep.c -Wall -Werror`
