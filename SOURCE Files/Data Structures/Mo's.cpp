struct Query {
    int l, r, id;
    long long ord;
};

struct Mo {

    int n, LOG, current_answer = 0;
    vector<int> A, freq;
    vector<Query> queries;

    // maxVal = maximum possible array value
    Mo(const vector<int>& a, int maxVal) : n(a.size()), A(a),
        freq(maxVal + 1, 0) {
        LOG = 0;
        while((1LL<<LOG)<n)
            LOG++;
    }

    // Calculate Hilbert order of coordinates (x, y)
    long long hilbertOrder(int x, int y, int pow, int rot = 0) const {
        if(pow==0)
            return 0;

        int hpow = 1<<(pow - 1);
        int seg = x<hpow ? (y<hpow ? 0 : 3)
            : (y<hpow ? 1 : 2);

        seg = (seg + rot) & 3;
        const int rotateDelta[4] = {3, 0, 0, 1};

        int nx = x & (hpow - 1);
        int ny = y & (hpow - 1);
        int nrot = (rot + rotateDelta[seg]) & 3;

        long long subSquareSize = 1LL<<(2 * pow - 2);
        long long ord = seg * subSquareSize;
        long long add = hilbertOrder(nx, ny, pow - 1, nrot);

        ord += (seg==1 or seg==2) ? add : subSquareSize - add - 1;
        return ord;
    }

    // Add an inclusive range query (0-based)
    void addQuery(int l, int r) {
        queries.push_back({l, r, (int)queries.size(),
            hilbertOrder(l, r, LOG)});
    }

    // Add element at index idx
    void add(int idx) {
        if(freq[A[idx]]++==0)
            current_answer++;
    }

    // Remove element at index idx
    void remove_(int idx) {
        if(--freq[A[idx]]==0)
            current_answer--;
    }

    // Process all queries and return answers in insertion order
    vector<int> solve() {
        fill(freq.begin(), freq.end(), 0);
        current_answer = 0;

        sort(queries.begin(), queries.end(),
            [](const Query& a, const Query& b) {
                return a.ord<b.ord;
            });

        vector<int> ans(queries.size());
        int curL = 0, curR = -1;

        for(const Query& qu : queries) {
            while(curL>qu.l) add(--curL);
            while(curR<qu.r) add(++curR);
            while(curL<qu.l) remove_(curL++);
            while(curR>qu.r) remove_(curR--);

            ans[qu.id] = current_answer;
        }
        return ans;
    }
};