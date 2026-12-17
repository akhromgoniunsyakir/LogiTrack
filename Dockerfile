FROM debian:bookworm-slim

# Install compiler C++ dan sertifikat
RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    g++ \
    ca-certificates && \
    rm -rf /var/lib/apt/lists/*

# Direktori kerja
WORKDIR /app

# Salin source code dan kebutuhan aplikasi
COPY server.cpp ./server.cpp
COPY include/ ./include/
COPY Data/ ./Data/
COPY public/ ./public/

# Kompilasi backend
RUN g++ -std=c++17 -O2 -Wall -Wextra \
    server.cpp -o LogiTrackServer

# Port default
ENV PORT=10000

EXPOSE 10000

# Jalankan server
CMD ["./LogiTrackServer"]
