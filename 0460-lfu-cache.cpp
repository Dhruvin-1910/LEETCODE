class LFUCache {
    struct Entry {
        int value;
        int frequency;
        list<int>::iterator position;
    };

    int capacity;
    int minFrequency = 0;
    unordered_map<int, Entry> entries;
    unordered_map<int, list<int>> buckets;

    void recordUse(Entry& entry) {
        int oldFrequency = entry.frequency;
        auto& oldBucket = buckets.at(oldFrequency);
        auto& newBucket = buckets[oldFrequency + 1];

        // Move the key to the front of its new frequency group.
        // splice preserves the iterator stored in entry.position.
        newBucket.splice(newBucket.begin(), oldBucket, entry.position);
        ++entry.frequency;

        if (oldBucket.empty()) {
            buckets.erase(oldFrequency);
            if (minFrequency == oldFrequency) {
                minFrequency = entry.frequency;
            }
        }
    }

public:
    LFUCache(int capacity) : capacity(capacity) {}

    int get(int key) {
        auto it = entries.find(key);
        if (it == entries.end()) return -1;

        recordUse(it->second);
        return it->second.value;
    }

    void put(int key, int value) {
        auto it = entries.find(key);
        if (it != entries.end()) {
            it->second.value = value;
            recordUse(it->second);
            return;
        }

        if (entries.size() == capacity) {
            auto& bucket = buckets.at(minFrequency);
            int victim = bucket.back();
            bucket.pop_back();
            entries.erase(victim);

            if (bucket.empty()) {
                buckets.erase(minFrequency);
            }
        }

        auto& bucket = buckets[1];
        bucket.push_front(key);
        entries.emplace(key, Entry{value, 1, bucket.begin()});
        minFrequency = 1;
    }
};
