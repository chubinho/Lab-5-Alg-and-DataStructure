CC      := C:/mingw64/bin/gcc.exe
CXX     := C:/mingw64/bin/g++.exe
CFLAGS  := -std=c11 -Wall -Wextra -O3 -I.
CXXFLAGS:= -std=c++17 -Wall -Wextra -O3 -I.

GTEST_INC  := -I./deps/googletest/googletest/include
GTEST_LIB  := -L./deps/googletest/build -L./deps/googletest/build/lib -lgtest -lgtest_main
BENCH_INC  := -I./deps/benchmark/include
BENCH_LIB  := -L./deps/benchmark/build/src -lbenchmark -lshlwapi -lpthread

APP   := graph_app.exe
TEST  := graph_tests.exe
BENCH := graph_benchmarks.exe

.PHONY: all clean deps test bench

all: $(APP) $(TEST) $(BENCH)

$(APP): graph.o main.o
	$(CC) $(CFLAGS) -o $@ $^

$(TEST): graph.o tests.o
	$(CXX) $(CXXFLAGS) $(GTEST_INC) -o $@ graph.o tests.o $(GTEST_LIB)

$(BENCH): graph.o benchmark.o
	$(CXX) $(CXXFLAGS) $(BENCH_INC) -DBENCHMARK_STATIC_DEFINE -o $@ graph.o benchmark.o $(BENCH_LIB)

graph.o: graph.c graph.h
	$(CC) $(CFLAGS) -c graph.c -o graph.o

main.o: main.c graph.h
	$(CC) $(CFLAGS) -c main.c -o main.o

tests.o: tests.cpp graph.h
	$(CXX) $(CXXFLAGS) $(GTEST_INC) -c tests.cpp -o tests.o

benchmark.o: benchmark.cpp graph.h
	$(CXX) $(CXXFLAGS) $(BENCH_INC) -DBENCHMARK_STATIC_DEFINE -c $< -o $@

run: $(APP)
	.\$(APP)
deps:
	@echo "==> Dependencies ready."

test: $(TEST)
	.\$(TEST)

bench: $(BENCH)
	.\$(BENCH) --benchmark_repetitions=5 --benchmark_min_time=0.5

clean:
	-del /q *.o $(APP) $(TEST) $(BENCH) 2>nul
	-del /q test_*.txt mst_result.txt input.txt 2>nul