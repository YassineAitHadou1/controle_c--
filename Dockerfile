# Petite image Linux avec le compilateur C++
FROM alpine:3.22
RUN apk add --no-cache g++

WORKDIR /app
COPY lib ./lib
COPY src ./src
RUN g++ -std=c++17 -Wall -pthread src/*.cpp -o reseau

# Les pages web sont servies par le programme C++
COPY web ./web

EXPOSE 8080
CMD ["./reseau"]
