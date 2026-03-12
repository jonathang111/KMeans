COMP = g++
COMPFLAG = -std=c++17 -g -Wall

Install: Src/main.cpp
	$(COMP) $(COMPFLAG) Src/main.cpp Src/ParserEngine/parser.cpp Src/KMeans/kmeans.cpp -o kmeans

ParserTest: Tests/ParserTest.cpp
	$(COMP) $(COMPFLAG) Tests/ParserTest.cpp Src/ParserEngine/parser.cpp -o ParserTest.exe

KMeansTest: Tests/KMeansTest.cpp
	$(COMP) $(COMPFLAG) Tests/KMeansTest.cpp Src/KMeans/kmeans.cpp -o KMeansTest.exe