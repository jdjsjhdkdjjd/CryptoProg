all: hash.exe

hash.exe: hash.cpp
	g++ hash.cpp -o hash.exe -I/ucrt64/include -L/ucrt64/lib -lcryptopp

clean:
	rm -f hash.exe