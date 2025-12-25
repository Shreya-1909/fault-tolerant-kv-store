
#include "kv_store.h"
#include <string>


KVStore::KVStore(int id) {
    wal.open("wal_" + std::to_string(id) + ".log", std::ios::app);
}

void KVStore::put(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(mtx);
    store[key] = value;
    wal << key << " " << value << std::endl;
}

bool KVStore::get(const std::string& key, std::string& value) {
    std::lock_guard<std::mutex> lock(mtx);
    if (store.count(key)) {
        value = store[key];
        return true;
    }
    return false;
}
