
#pragma once
#include <atomic>
#include <thread>

class RaftNode {
public:
    RaftNode(int id);
    bool isLeader() const;

private:
    int nodeId;
    std::atomic<bool> leader;
    void electionLoop();
};
