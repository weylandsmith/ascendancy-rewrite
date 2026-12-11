// scratch probe: port tail statistics over 200 seeds (tSYS2LANES-10)
#include "game/mapgen.h"
#include "game/starstat.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <vector>
namespace fs = std::filesystem;
using ascend::game::Galaxy;
using ascend::game::Lane;
using ascend::game::MapConfig;
using ascend::game::MapGenerator;
using ascend::game::StarStats;
namespace ag = ascend::game;

static std::vector<std::vector<int>> comps(const std::vector<Lane>& lanes, int n) {
    std::vector<std::vector<int>> adj(n);
    for (auto& l : lanes) { adj[l.a].push_back(l.b); adj[l.b].push_back(l.a); }
    std::vector<char> seen(n, 0);
    std::vector<std::vector<int>> out;
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        std::vector<int> c{s}, st{s}; seen[s] = 1;
        while (!st.empty()) { int x = st.back(); st.pop_back();
            for (int y : adj[x]) if (!seen[y]) { seen[y]=1; c.push_back(y); st.push_back(y);} }
        out.push_back(c);
    }
    return out;
}

int main() {
    auto st = StarStats::load("/home/hrethric/projects/ascendancy/extracted/ascend00/starstat.txt");
    if (!st) { printf("no starstat\n"); return 1; }
    std::string err;
    auto names = ag::loadStarNames("/home/hrethric/projects/ascendancy/extracted/ascend00/names.txt", &err);
    int headSum = 0, tailSum = 0, redSum = 0, passTailMin = 999, passTailMax = 0;
    double degSum = 0; int nConn0 = 0; long dupSum = 0;
    const int N = 50;
    for (unsigned s = 1; s <= 200; ++s) {
        MapConfig cfg; cfg.seed = s * 7919u;
        Galaxy g = MapGenerator(cfg, *st, names).generate();
        int n = int(g.stars.size());
        std::vector<Lane> head; int nconn = 0;
        for (auto& l : g.lanes) { if (l.connector) ++nconn; else head.push_back(l); }
        auto hc = comps(head, n);
        std::vector<int> compOf(n, -1);
        for (size_t i = 0; i < hc.size(); ++i) for (int x : hc[i]) compOf[x] = int(i);
        int red = 0;
        // count redundant tail edges in creation order over the head graph
        std::vector<int> uf(n); for (int i=0;i<n;++i) uf[i]=i;
        auto find=[&](int x){ while(uf[x]!=x){uf[x]=uf[uf[x]];x=uf[x];} return x; };
        for (auto& l : head) { int a=find(l.a), b=find(l.b); if(a!=b) uf[a]=b; }
        for (auto& l : g.lanes) if (l.connector) {
            int a=find(l.a), b=find(l.b);
            if (a==b) ++red; else uf[a]=b;
        }
        std::vector<unsigned long long> keys;
        for (auto& l : g.lanes) keys.push_back((unsigned long long)(l.a<l.b?l.a:l.b)<<16 | (unsigned)(l.a<l.b?l.b:l.a));
        std::sort(keys.begin(), keys.end());
        long dup = keys.size() - (std::unique(keys.begin(),keys.end()) - keys.begin());
        headSum += int(head.size()); tailSum += nconn; redSum += red;
        degSum += g.meanDegree(); dupSum += dup;
        if (nconn < passTailMin) passTailMin = nconn;
        if (nconn > passTailMax) passTailMax = nconn;
        if (nconn == 0) ++nConn0;
        if (comps(g.lanes, n).size() != 1) printf("seed %u NOT CONNECTED\n", s);
        for (auto& l : g.lanes) if (l.connector && compOf[l.a]==compOf[l.b]) {} // expected sometimes
    }
    printf("200 seeds n=50: head mean %.2f  tail mean %.2f (min %d max %d)  redundant tail mean %.2f\n",
           headSum/200.0, tailSum/200.0, passTailMin, passTailMax, redSum/200.0);
    printf("mean degree mean %.3f   dup edges total %ld   zero-tail seeds %d\n",
           degSum/200.0, dupSum, nConn0);
    return 0;
}
