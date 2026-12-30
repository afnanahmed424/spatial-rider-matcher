#include <bits/stdc++.h>
using namespace std;

struct Rider {
    int id;
    double x, y;
    bool free;
};

struct Order {
    int id;
    double x, y;
};

struct Box {
    double x, y, w, h;
};

double dist2(double x1, double y1, double x2, double y2) {
    double dx = x1 - x2;
    double dy = y1 - y2;
    return dx * dx + dy * dy;
}

bool inBox(Box b, double x, double y) {
    return x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h;
}

bool boxHit(Box b, double x, double y, double r) {
    double nx = max(b.x, min(x, b.x + b.w));
    double ny = max(b.y, min(y, b.y + b.h));
    return dist2(x, y, nx, ny) <= r * r;
}

struct Node {
    Box b;
    int depth;
    vector<int> ids;
    Node* ch[4];

    Node(Box box, int d) {
        b = box;
        depth = d;
        ch[0] = ch[1] = ch[2] = ch[3] = NULL;
    }
};

struct QuadTree {
    Node* root;
    vector<Rider>* riders;

    QuadTree(vector<Rider>* r) {
        riders = r;
        root = new Node({0, 0, 1000, 1000}, 0);
    }

    int quad(Box b, double x, double y) {
        double mx = b.x + b.w / 2;
        double my = b.y + b.h / 2;
        if (x < mx && y < my) return 0;
        if (x >= mx && y < my) return 1;
        if (x < mx && y >= my) return 2;
        return 3;
    }

    void split(Node* n) {
        double hw = n->b.w / 2;
        double hh = n->b.h / 2;
        n->ch[0] = new Node({n->b.x, n->b.y, hw, hh}, n->depth + 1);
        n->ch[1] = new Node({n->b.x + hw, n->b.y, hw, hh}, n->depth + 1);
        n->ch[2] = new Node({n->b.x, n->b.y + hh, hw, hh}, n->depth + 1);
        n->ch[3] = new Node({n->b.x + hw, n->b.y + hh, hw, hh}, n->depth + 1);
        for (int id : n->ids) {
            Rider r = (*riders)[id];
            int q = quad(n->b, r.x, r.y);
            n->ch[q]->ids.push_back(id);
        }
        n->ids.clear();
    }

    void add(Node* n, int id) {
        Rider r = (*riders)[id];
        if (!inBox(n->b, r.x, r.y)) return;
        if (n->ch[0] != NULL) {
            add(n->ch[quad(n->b, r.x, r.y)], id);
            return;
        }
        n->ids.push_back(id);
        if ((int)n->ids.size() > 8 && n->depth < 8) split(n);
    }

    void add(int id) {
        add(root, id);
    }

    void search(Node* n, double x, double y, double r, vector<int>& out) {
        if (!boxHit(n->b, x, y, r)) return;
        if (n->ch[0] == NULL) {
            for (int id : n->ids) out.push_back(id);
            return;
        }
        for (int i = 0; i < 4; i++) search(n->ch[i], x, y, r, out);
    }

    vector<int> nearIds(double x, double y, double r, int k) {
        vector<int> cand;
        search(root, x, y, r, cand);
        priority_queue<pair<double, int>> pq;
        for (int id : cand) {
            Rider rd = (*riders)[id];
            if (!rd.free) continue;
            double d = dist2(x, y, rd.x, rd.y);
            if (d <= r * r) {
                pq.push({d, id});
                if ((int)pq.size() > k) pq.pop();
            }
        }
        vector<pair<double, int>> got;
        while (!pq.empty()) {
            got.push_back(pq.top());
            pq.pop();
        }
        sort(got.begin(), got.end());
        vector<int> ans;
        for (auto p : got) ans.push_back(p.second);
        return ans;
    }
};

vector<int> bruteNear(vector<Rider>& riders, double x, double y, double r, int k) {
    priority_queue<pair<double, int>> pq;
    for (Rider rd : riders) {
        if (!rd.free) continue;
        double d = dist2(x, y, rd.x, rd.y);
        if (d <= r * r) {
            pq.push({d, rd.id});
            if ((int)pq.size() > k) pq.pop();
        }
    }
    vector<pair<double, int>> got;
    while (!pq.empty()) {
        got.push_back(pq.top());
        pq.pop();
    }
    sort(got.begin(), got.end());
    vector<int> ans;
    for (auto p : got) ans.push_back(p.second);
    return ans;
}

string geohash(double x, double y) {
    string chars = "0123456789bcdefghjkmnpqrstuvwxyz";
    double lon = -180 + (x / 1000.0) * 360;
    double lat = -90 + (y / 1000.0) * 180;
    double lonRange[2] = {-180, 180};
    double latRange[2] = {-90, 90};
    string out = "";
    bool even = true;
    int bit = 0, ch = 0;
    while ((int)out.size() < 6) {
        if (even) {
            double mid = (lonRange[0] + lonRange[1]) / 2;
            if (lon >= mid) {
                ch = ch * 2 + 1;
                lonRange[0] = mid;
            } else {
                ch = ch * 2;
                lonRange[1] = mid;
            }
        } else {
            double mid = (latRange[0] + latRange[1]) / 2;
            if (lat >= mid) {
                ch = ch * 2 + 1;
                latRange[0] = mid;
            } else {
                ch = ch * 2;
                latRange[1] = mid;
            }
        }
        even = !even;
        bit++;
        if (bit == 5) {
            out += chars[ch];
            bit = 0;
            ch = 0;
        }
    }
    return out;
}

vector<Rider> makeRiders(int n, int seed) {
    mt19937 rng(seed);
    uniform_real_distribution<double> pos(0, 1000);
    vector<Rider> riders;
    for (int i = 0; i < n; i++) {
        riders.push_back({i, pos(rng), pos(rng), i % 5 != 0});
    }
    return riders;
}

vector<Order> makeOrders(int n, int seed) {
    mt19937 rng(seed);
    uniform_real_distribution<double> pos(0, 1000);
    vector<Order> orders;
    for (int i = 0; i < n; i++) orders.push_back({i, pos(rng), pos(rng)});
    return orders;
}

int main() {
    cout << "Spatial Delivery Rider & Geofence Matcher\n";
    cout << "Sample geohash for order at (250, 750): " << geohash(250, 750) << "\n\n";

    vector<Rider> testRiders = makeRiders(2000, 11);
    vector<Order> testOrders = makeOrders(50, 12);
    QuadTree testTree(&testRiders);
    for (int i = 0; i < (int)testRiders.size(); i++) testTree.add(i);

    bool ok = true;
    for (Order o : testOrders) {
        vector<int> a = bruteNear(testRiders, o.x, o.y, 90, 5);
        vector<int> b = testTree.nearIds(o.x, o.y, 90, 5);
        if (a != b) ok = false;
    }
    cout << "Correctness test: " << (ok ? "PASS" : "FAIL") << "\n";

    // Busy rider excluded, rider exactly on the radius included, one just outside excluded.
    vector<Rider> edgeRiders = {
        {0, 103, 104, true},
        {1, 101, 100, false},
        {2, 190, 100, true},
        {3, 191, 100, true},
        {4, 106, 108, true}
    };
    QuadTree edgeTree(&edgeRiders);
    for (int i = 0; i < (int)edgeRiders.size(); i++) edgeTree.add(i);
    vector<int> edgeExpected = {0, 4, 2};
    bool edgeOk = bruteNear(edgeRiders, 100, 100, 90, 5) == edgeExpected
               && edgeTree.nearIds(100, 100, 90, 5) == edgeExpected;
    cout << "Edge-case test: " << (edgeOk ? "PASS" : "FAIL") << "\n\n";
    if (!ok || !edgeOk) return 1;

    int sizes[3] = {100, 10000, 100000};
    int queries = 200;
    cout << "Benchmark: nearest 5 free riders within radius 90\n";
    cout << "Riders\tBrute ms\tBrute QPS\tQuadtree ms\tQuadtree QPS\n";

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        vector<Rider> riders = makeRiders(n, 7);
        vector<Order> orders = makeOrders(queries, 8);
        QuadTree tree(&riders);
        for (int i = 0; i < n; i++) tree.add(i);

        auto t1 = chrono::high_resolution_clock::now();
        long long sink1 = 0;
        for (Order o : orders) sink1 += bruteNear(riders, o.x, o.y, 90, 5).size();
        auto t2 = chrono::high_resolution_clock::now();

        long long sink2 = 0;
        for (Order o : orders) sink2 += tree.nearIds(o.x, o.y, 90, 5).size();
        auto t3 = chrono::high_resolution_clock::now();

        double bruteMs = chrono::duration<double, milli>(t2 - t1).count();
        double treeMs = chrono::duration<double, milli>(t3 - t2).count();
        double bruteQps = queries / (bruteMs / 1000.0);
        double treeQps = queries / (treeMs / 1000.0);

        cout << n << "\t" << fixed << setprecision(2) << bruteMs << "\t\t" << (long long)bruteQps
             << "\t\t" << treeMs << "\t\t" << (long long)treeQps << "\n";
        if (sink1 != sink2) cout << "Warning: result count mismatch\n";
    }

    return 0;
}
