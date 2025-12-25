
#pragma once
#include <unordered_map>
#include <mutex>
#include <fstream>

class KVStore {
public:
    KVStore(int id);
    void put(const std::string& key, const std::string& value);
    bool get(const std::string& key, std::string& value);

private:
    std::unordered_map<std::string, std::string> store;
    std::mutex mtx;
    std::ofstream wal;
};
