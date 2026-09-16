all: build

build:
	@echo "Build Started"
	g++ -o sampleapp ./src/main.cpp ./src/sample_function.cpp -I.
	@echo "Build Complete"
	./sampleapp

clean:
	@echo "Cleaning up"
	rm *.o sampleapp