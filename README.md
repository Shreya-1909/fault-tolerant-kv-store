
# Fault-Tolerant Distributed KV Storage Cluster

## Overview
This project is a **fault-tolerant distributed key-value store** implemented in **C++20** using **gRPC** and a simplified **Raft consensus** mechanism.

Features:
- Leader-based replication (Raft-style)
- Write-Ahead Logging (WAL)
- Quorum-based writes
- Automatic leader election
- Fault tolerance (2 node failures in 5-node cluster)
- Thread-safe storage
- Simple CLI client

This is a **teaching-grade but production-structured** implementation suitable for interviews and portfolios.

---

## Architecture
- `raft_node.cpp` – Raft leader election & log replication
- `kv_store.cpp` – Thread-safe key-value store + WAL
- `server.cpp` – gRPC server exposing KV APIs
- `client.cpp` – CLI client
- `proto/kv.proto` – gRPC definitions

---

## Requirements
- C++20
- cmake >= 3.20
- grpc
- protobuf
- clang or gcc

### macOS
```bash
brew install cmake grpc protobuf
```

### Ubuntu
```bash
sudo apt install cmake build-essential protobuf-compiler libgrpc++-dev
```

---

## Build
```bash
mkdir build && cd build
cmake ..
make
```

---

## Run Cluster (3 nodes)
```bash
./kv_server 0
./kv_server 1
./kv_server 2
```

## Run Client
```bash
./kv_client put key1 value1
./kv_client get key1
```

---

## Failure Test
Kill leader process → followers elect new leader automatically.

---

## Notes
- Raft logic simplified for clarity
- WAL ensures durability
- Thread-safe using mutexes
- Easily extensible to sharding / snapshots

---

## Author
Shreya Havaldar
