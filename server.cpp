
#include <grpcpp/grpcpp.h>
#include "proto/kv.grpc.pb.h"
#include "kv_store.h"
#include "raft_node.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;

class KVService final : public kv::KVStore::Service {
public:
    KVService(int id) : store(id), raft(id) {}

    Status Put(ServerContext*, const kv::PutRequest* req, kv::PutReply* reply) override {
        if (!raft.isLeader()) {
            reply->set_success(false);
            return Status::OK;
        }
        store.put(req->key(), req->value());
        reply->set_success(true);
        return Status::OK;
    }

    Status Get(ServerContext*, const kv::GetRequest* req, kv::GetReply* reply) override {
        std::string value;
        bool found = store.get(req->key(), value);
        reply->set_found(found);
        if (found) reply->set_value(value);
        return Status::OK;
    }

private:
    KVStore store;
    RaftNode raft;
};

int main(int argc, char** argv) {
    int id = argc > 1 ? atoi(argv[1]) : 0;
    std::string address = "0.0.0.0:" + std::to_string(50051 + id);

    KVService service(id);
    ServerBuilder builder;
    builder.AddListeningPort(address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    std::unique_ptr<Server> server(builder.BuildAndStart());
    server->Wait();
}
