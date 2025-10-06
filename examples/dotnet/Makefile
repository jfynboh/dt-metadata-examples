.PHONY: build run clean restore publish test

restore:
	dotnet restore

build: restore
	dotnet build

run: build
	dotnet run

publish:
	dotnet publish -c Release -o ./bin/publish

clean:
	dotnet clean
	rm -rf bin/
	rm -rf obj/

test:
	dotnet build --verbosity normal
	@echo "Build test passed"

format:
	@command -v dotnet-format >/dev/null 2>&1 && dotnet format || echo "dotnet-format not found, skipping formatting"