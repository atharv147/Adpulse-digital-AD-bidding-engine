#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <vector>
#include <stack>
#include <queue>
#include <algorithm>
#include <tuple>
#include <functional>
using namespace std;

struct TrieNode {
    map<char, TrieNode*> child;
    string id;
};

struct Trie {
    TrieNode* root = new TrieNode();

    void insert(string word, string id) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->child[c]) node->child[c] = new TrieNode();
            node = node->child[c];
        }
        node->id = id;
    }

    string search(string word) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->child.count(c)) return "";
            node = node->child[c];
        }
        return node->id;
    }

    void collect(TrieNode* node, string word, vector<string>& result) {
        if (!node->id.empty()) result.push_back(word + " = " + node->id);
        for (auto it : node->child) {
            collect(it.second, word + it.first, result);
        }
    }

    vector<string> prefixSearch(string prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            if (!node->child.count(c)) return {};
            node = node->child[c];
        }

        vector<string> result;
        collect(node, prefix, result);
        return result;
    }
};

struct BidRecord {
    string advertiser, space;
    double oldPrice, newPrice;
};

struct BidHistory {
    stack<BidRecord> history;

    void record(string adv, string space, double oldP, double newP) {
        history.push({adv, space, oldP, newP});
        cout << "Bid updated: " << adv << " on " << space << " from $" << oldP << " to $" << newP << "\n";
    }

    void undo() {
        if (history.empty()) {
            cout << "No bid history to undo.\n";
            return;
        }

        BidRecord last = history.top();
        history.pop();

        cout << "Undo successful. " << last.advertiser << " reverted to $" << last.oldPrice << "\n";
    }
};

struct Bid {
    string requestId, advertiser;
    double amount, qualityScore;
};

struct AuctionQueue {
    queue<Bid> bids;

    void addBid(Bid b) {
        bids.push(b);
        cout << "Bid added to queue: " << b.requestId << " by " << b.advertiser << "\n";
    }

    bool empty() {
        return bids.empty();
    }

    Bid front() {
        Bid b = bids.front();
        bids.pop();
        return b;
    }
};

struct Advertiser {
    string name;
    double limit;
    bool approved;
};

struct BidderMap {
    unordered_map<string, Advertiser> data;

    void add(string id, Advertiser adv) {
        data[id] = adv;
    }

    bool verify(string id, double amount) {
        if (!data.count(id)) {
            cout << "Verification failed: advertiser not found.\n";
            return false;
        }

        if (!data[id].approved) {
            cout << "Verification failed: advertiser not approved.\n";
            return false;
        }

        if (amount > data[id].limit) {
            cout << "Verification failed: bid exceeds limit.\n";
            return false;
        }

        cout << "Verified: " << data[id].name << "\n";
        return true;
    }
};

struct RankedBid {
    string advertiser;
    double bid, qualityScore, ecpm;

    bool operator<(const RankedBid& other) const {
        return ecpm < other.ecpm;
    }
};

struct ValueSorter {
    priority_queue<RankedBid> pq;

    void add(string adv, double bid, double qs) {
        double ecpm = bid * qs;
        pq.push({adv, bid, qs, ecpm});
        cout << "Ranked " << adv << " with eCPM = " << ecpm << "\n";
    }

    void runAuction() {
        if (pq.empty()) {
            cout << "No valid bids available for auction.\n";
            return;
        }

        RankedBid winner = pq.top();
        pq.pop();

        cout << "Auction Winner: " << winner.advertiser << "\n";
        cout << "Winning Bid: $" << winner.bid << "\n";
        cout << "eCPM: " << winner.ecpm << "\n";
    }
};

struct Graph {
    int V;
    vector<string> names;
    vector<vector<pair<int, double>>> adj;

    Graph(int v) {
        V = v;
        names.resize(v);
        adj.resize(v);
    }

    void addEdge(int u, int v, double latency) {
        adj[u].push_back({v, latency});
        adj[v].push_back({u, latency});
    }

    void dijkstra(int src, int dest) {
        vector<double> dist(V, 1e9);
        vector<int> parent(V, -1);

        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            int u = pq.top().second;
            double cost = pq.top().first;
            pq.pop();

            if (cost > dist[u]) continue;

            for (auto edge : adj[u]) {
                int v = edge.first;
                double w = edge.second;

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[dest] == 1e9) {
            cout << "No route found.\n";
            return;
        }

        vector<int> path;
        for (int v = dest; v != -1; v = parent[v]) {
            path.push_back(v);
        }

        reverse(path.begin(), path.end());

        cout << "Fastest route: ";
        for (int i = 0; i < path.size(); i++) {
            cout << names[path[i]];
            if (i + 1 < path.size()) cout << " -> ";
        }

        cout << "\nTotal Latency: " << dist[dest] << "ms\n";
    }
};

void greedyRevenueBalancer() {
    vector<pair<string, double>> slots = {
        {"Slot-A", 2.0},
        {"Slot-B", 3.0},
        {"Slot-C", 1.5}
    };

    vector<tuple<string, double, double>> advertisers = {
        {"ADV001", 9.0, 8.5},
        {"ADV002", 6.5, 9.0},
        {"ADV003", 7.8, 7.2}
    };

    sort(advertisers.begin(), advertisers.end(), [](auto a, auto b) {
        return get<1>(a) * get<2>(a) > get<1>(b) * get<2>(b);
    });

    vector<bool> filled(slots.size(), false);
    double total = 0;

    cout << "Greedy Slot Assignment:\n";

    for (auto adv : advertisers) {
        string id = get<0>(adv);
        double bid = get<1>(adv);

        for (int i = 0; i < slots.size(); i++) {
            if (!filled[i] && bid >= slots[i].second) {
                filled[i] = true;
                total += bid;
                cout << slots[i].first << " assigned to " << id << " for $" << bid << "\n";
                break;
            }
        }
    }

    cout << "Total Revenue: $" << total << "\n";
}

int main() {
    Trie trie;
    BidHistory history;
    AuctionQueue auctionQueue;
    BidderMap bidderMap;
    ValueSorter sorter;

    trie.insert("news/tech/ai", "TC001");
    trie.insert("news/tech/gadgets", "TC002");
    trie.insert("news/sports", "SP001");
    trie.insert("entertainment", "EN001");

    bidderMap.add("ADV001", {"TechCorp", 500, true});
    bidderMap.add("ADV002", {"ShopNow", 300, true});
    bidderMap.add("ADV003", {"SportsGear", 200, true});
    bidderMap.add("ADV999", {"FraudAds", 100, false});

    Graph graph(5);
    graph.names = {"AdServer", "Exchange-A", "Exchange-B", "Publisher-ESPN", "CDN"};

    graph.addEdge(0, 1, 5);
    graph.addEdge(0, 2, 8);
    graph.addEdge(1, 3, 3);
    graph.addEdge(1, 4, 2);
    graph.addEdge(4, 3, 1.5);

    int choice;

    do {
        cout << "\n=== AdPulse Bidding Engine ===\n";
        cout << "1. Search Ad Space\n";
        cout << "2. Prefix Search Ad Spaces\n";
        cout << "3. Add Bid Request\n";
        cout << "4. Run Auction\n";
        cout << "5. Record Bid Change\n";
        cout << "6. Undo Last Bid Change\n";
        cout << "7. Find Fastest Route\n";
        cout << "8. Run Greedy Revenue Balancer\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string url;
            cout << "Enter exact ad space URL: ";
            cin >> url;

            string result = trie.search(url);

            if (result.empty())
                cout << "Ad space not found.\n";
            else
                cout << "Ad Space ID: " << result << "\n";
        }

        else if (choice == 2) {
            string prefix;
            cout << "Enter prefix: ";
            cin >> prefix;

            vector<string> results = trie.prefixSearch(prefix);

            if (results.empty()) {
                cout << "No matching ad spaces found.\n";
            } else {
                cout << "Matching ad spaces:\n";
                for (string s : results)
                    cout << s << "\n";
            }
        }

        else if (choice == 3) {
            Bid b;

            cout << "Enter Request ID: ";
            cin >> b.requestId;

            cout << "Enter Advertiser ID: ";
            cin >> b.advertiser;

            cout << "Enter Bid Amount: ";
            cin >> b.amount;

            cout << "Enter Quality Score: ";
            cin >> b.qualityScore;

            auctionQueue.addBid(b);
        }

        else if (choice == 4) {
            while (!auctionQueue.empty()) {
                Bid b = auctionQueue.front();

                if (bidderMap.verify(b.advertiser, b.amount)) {
                    sorter.add(b.advertiser, b.amount, b.qualityScore);
                }
            }

            sorter.runAuction();
        }

        else if (choice == 5) {
            string adv, space;
            double oldP, newP;

            cout << "Enter Advertiser ID: ";
            cin >> adv;

            cout << "Enter Ad Space ID: ";
            cin >> space;

            cout << "Enter Old Price: ";
            cin >> oldP;

            cout << "Enter New Price: ";
            cin >> newP;

            history.record(adv, space, oldP, newP);
        }

        else if (choice == 6) {
            history.undo();
        }

        else if (choice == 7) {
            int src, dest;

            cout << "Nodes:\n";
            for (int i = 0; i < graph.names.size(); i++) {
                cout << i << ". " << graph.names[i] << "\n";
            }

            cout << "Enter source node number: ";
            cin >> src;

            cout << "Enter destination node number: ";
            cin >> dest;

            if (src >= 0 && src < 5 && dest >= 0 && dest < 5)
                graph.dijkstra(src, dest);
            else
                cout << "Invalid nodes.\n";
        }

        else if (choice == 8) {
            greedyRevenueBalancer();
        }

        else if (choice == 9) {
            cout << "Exiting AdPulse.\n";
        }

        else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 9);

    return 0;
}
