struct DynamicMEX
{
private:
    vector<vector<uint64_t>> levels;
    vector<int> freq;
    int n;

    inline void flip(int x)
    {
        for (auto &level : levels)
        {
            int b = x >> 6;
            uint64_t old = level[b];

            level[b] ^= 1ULL << (x & 63);

            if ((old == 0) == (level[b] == 0))
                break;

            x = b;
        }
    }

public:
    void init(int N)
    {
        n = N;
        freq.assign(n + 1, 0);
        levels.clear();

        int sz = n + 1;

        while (true)
        {
            int blocks = (sz + 63) / 64;

            levels.emplace_back(blocks, ~0ULL);

            if (sz & 63)
                levels.back().back() =
                    (1ULL << (sz & 63)) - 1;

            if (blocks == 1)
                break;

            sz = blocks;
        }
    }

    inline void add(int x)
    {
        if (x < 0 || x > n) return;

        if (freq[x]++ == 0)
            flip(x);
    }

    inline void remove(int x)
    {
        if (x < 0 || x > n) return;

        if (freq[x] == 0) return;

        if (--freq[x] == 0)
            flip(x);
    }

    inline int get() const
    {
        if (levels.back()[0] == 0)
            return n + 1;

        int x = 0;

        for (int i = (int)levels.size() - 1; i >= 0; i--)
        {
            x = (x << 6) +
                __builtin_ctzll(levels[i][x]);
        }

        return x;
    }

    inline int count(int x) const
    {
        if (x < 0 || x > n) return 0;
        return freq[x];
    }
};
