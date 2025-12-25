
#include <grpcpp/grpcpp.h>
#include "proto/kv.grpc.pb.h"
#include <iostream>

int main(int argc, char** argv) {
    auto channel = grpc::CreateChannel("localhost:50051", grpc::InsecureChannelCredentials());
    auto stub = kv::KVStore::NewStub(channel);

    if (argc < 3) return 0;

    if (std::string(argv[1]) == "put") {
        kv::PutRequest req;
        kv::PutReply reply;
        grpc::ClientContext ctx;

        req.set_key(argv[2]);
        req.set_value(argv[3]);
        stub->Put(&ctx, req, &reply);
        std::cout << "Put success: " << reply.success() << std::endl;
    }

    if (std::string(argv[1]) == "get") {
        kv::GetRequest req;
        kv::GetReply reply;
        grpc::ClientContext ctx;

        req.set_key(argv[2]);
        stub->Get(&ctx, req, &reply);
        if (reply.found())
            std::cout << reply.value() << std::endl;
        else
            std::cout << "Not found" << std::endl;
    }
}
