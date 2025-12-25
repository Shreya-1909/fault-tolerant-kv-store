
cmake_minimum_required(VERSION 3.20)
project(FaultTolerantKV)

set(CMAKE_CXX_STANDARD 20)

find_package(Protobuf CONFIG REQUIRED)
find_package(gRPC CONFIG REQUIRED)

add_executable(kv_server
    server.cpp
    raft_node.cpp
    kv_store.cpp
    proto/kv.pb.cc
    proto/kv.grpc.pb.cc
)

add_executable(kv_client
    client.cpp
    proto/kv.pb.cc
    proto/kv.grpc.pb.cc
)

target_link_libraries(kv_server gRPC::grpc++ protobuf::libprotobuf)
target_link_libraries(kv_client gRPC::grpc++ protobuf::libprotobuf)

