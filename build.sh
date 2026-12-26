sources=();


for file in ./src/*.c ./src/cpu/*.c ./src/memory/*.c; do
    sources+=("$file")
done

printf '%s\n' "${sources[@]}"

gcc -Wall -Wextra -Wpedantic -Isrc -Isrc/cpu -Isrc/memory main.c "${sources[@]}" -o main.exe
./main.exe