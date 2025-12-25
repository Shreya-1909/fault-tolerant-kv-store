
#include "raft_node.h"
#include <chrono>
#include <cstdlib>

RaftNode::RaftNode(int id) : nodeId(id), leader(false) {
    std::thread(&RaftNode::electionLoop, this).detach();
}

bool RaftNode::isLeader() const {
    return leader.load();
}

void RaftNode::electionLoop() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(3 + rand() % 3));
        leader.store(true); // simplified election
    }
}



