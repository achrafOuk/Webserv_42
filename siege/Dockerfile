FROM debian:11.11-slim

RUN apt-get update -y && \
    DEBIAN_FRONTEND=noninteractive apt-get install  \
    siege  build-essential valgrind make lldb -y --no-install-recommends && \
    apt-get clean && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY .. /app

CMD ["sh", "-c", "while true; do sleep 1; done"]