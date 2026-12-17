//线段树: 单点改/区间加/双lazy/二分
//约定: 区间均为 1-indexed 闭区间 [l, r]; 求和统一用 ll
//选择:
//  单点改 + 区间查(和/最值)    -> 1. 迭代版, 最短最快
//  区间加 + 区间和            -> 2. 递归 lazy
//  区间加 + 区间最值          -> 3. 递归 lazy(最值版)
//  区间赋值 + 区间加 + 区间和  -> 4. 双 lazy
//  第 k 个 1 / 第一个 >= x    -> 5. 线段树二分
//注意:
//  - 递归版数组开 4 * N; 多组数据每次 build 前清 lazy
//  - 迭代版叶子是 sz + (p - 1), 外部仍传 1-indexed 下标
//  - 求和用 ll, 避免溢出

//---------------- 1. 单点修改 + 区间查询(迭代) ----------------
//默认: 单点取 max, 区间查 max; 求和/赋值按注释改 3 处
struct SegTree {
    int sz;
    vector<ll> t;

    void init(int n, ll init_val = -INFLL) {    //求和传 0, 求 min 传 INFLL
        sz = 1;
        while(sz < n)    sz <<= 1;
        t.assign(2 * sz, init_val);
    }

    void update(int p, ll v) {                  //1-indexed
        p = sz + p - 1;
        t[p] = max(t[p], v);                    //求和改 +=, 赋值改 =
        for(p >>= 1; p; p >>= 1)
            t[p] = max(t[2 * p], t[2 * p + 1]); //求和改 +
    }

    ll query(int l, int r) {                    //[l, r]
        ll res = -INFLL;                        //求和改 0, 求 min 改 INFLL
        l = sz + l - 1;
        r = sz + r;                             //转成开区间
        while(l < r) {
            if(l & 1)    res = max(res, t[l++]);
            if(r & 1)    res = max(res, t[--r]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

//---------------- 2. 区间加 + 区间求和(递归 lazy) ----------------
//需预定义: int n; ll a[N]; ll sum[4 * N], lazy[4 * N];
void build(int p, int l, int r) {
    if(l == r) {
        sum[p] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(2 * p, l, mid);
    build(2 * p + 1, mid + 1, r);
    sum[p] = sum[2 * p] + sum[2 * p + 1];
}

void push_down(int p, int l, int r) {
    if(lazy[p] == 0)    return;
    int mid = (l + r) >> 1;
    int llen = mid - l + 1, rlen = r - mid;
    lazy[2 * p] += lazy[p];
    sum[2 * p] += lazy[p] * llen;
    lazy[2 * p + 1] += lazy[p];
    sum[2 * p + 1] += lazy[p] * rlen;
    lazy[p] = 0;
}

void update(int p, int l, int r, int ql, int qr, ll val) {
    if(ql <= l && r <= qr) {
        sum[p] += val * (r - l + 1);
        lazy[p] += val;
        return;
    }
    push_down(p, l, r);
    int mid = (l + r) >> 1;
    if(ql <= mid)    update(2 * p, l, mid, ql, qr, val);
    if(qr > mid)     update(2 * p + 1, mid + 1, r, ql, qr, val);
    sum[p] = sum[2 * p] + sum[2 * p + 1];
}

ll query(int p, int l, int r, int ql, int qr) {
    if(ql <= l && r <= qr)    return sum[p];
    push_down(p, l, r);
    int mid = (l + r) >> 1;
    ll res = 0;
    if(ql <= mid)    res += query(2 * p, l, mid, ql, qr);
    if(qr > mid)     res += query(2 * p + 1, mid + 1, r, ql, qr);
    return res;
}

//---------------- 3. 区间加 + 区间最值(递归 lazy) ----------------
//需预定义: ll mx[4 * N], lazy_mx[4 * N]; 求 min 时把 max 换 min, 初值换 INFLL
void build_mx(int p, int l, int r) {
    if(l == r) {
        mx[p] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build_mx(2 * p, l, mid);
    build_mx(2 * p + 1, mid + 1, r);
    mx[p] = max(mx[2 * p], mx[2 * p + 1]);
}

void push_down_mx(int p) {
    if(lazy_mx[p] == 0)    return;
    mx[2 * p] += lazy_mx[p];
    lazy_mx[2 * p] += lazy_mx[p];
    mx[2 * p + 1] += lazy_mx[p];
    lazy_mx[2 * p + 1] += lazy_mx[p];
    lazy_mx[p] = 0;
}

void update_mx(int p, int l, int r, int ql, int qr, ll val) {
    if(ql <= l && r <= qr) {
        mx[p] += val;
        lazy_mx[p] += val;
        return;
    }
    push_down_mx(p);
    int mid = (l + r) >> 1;
    if(ql <= mid)    update_mx(2 * p, l, mid, ql, qr, val);
    if(qr > mid)     update_mx(2 * p + 1, mid + 1, r, ql, qr, val);
    mx[p] = max(mx[2 * p], mx[2 * p + 1]);
}

ll query_mx(int p, int l, int r, int ql, int qr) {
    if(ql <= l && r <= qr)    return mx[p];
    push_down_mx(p);
    int mid = (l + r) >> 1;
    ll res = -INFLL;
    if(ql <= mid)    res = max(res, query_mx(2 * p, l, mid, ql, qr));
    if(qr > mid)     res = max(res, query_mx(2 * p + 1, mid + 1, r, ql, qr));
    return res;
}

//---------------- 4. 区间赋值 + 区间加 + 区间求和(双 lazy) ----------------
//需预定义: ll sum2[4 * N], setlz[4 * N], addlz[4 * N]; bool has_set2[4 * N];
//约定: 赋值优先; 有赋值标记时再 add, 直接累加到 setlz 上
void apply_set2(int p, ll val, int len) {
    sum2[p] = val * len;
    setlz[p] = val;
    has_set2[p] = true;
    addlz[p] = 0;
}

void apply_add2(int p, ll val, int len) {
    sum2[p] += val * len;
    if(has_set2[p])    setlz[p] += val;
    else    addlz[p] += val;
}

void push_down2(int p, int l, int r) {
    int mid = (l + r) >> 1;
    int llen = mid - l + 1, rlen = r - mid;
    if(has_set2[p]) {
        apply_set2(2 * p, setlz[p], llen);
        apply_set2(2 * p + 1, setlz[p], rlen);
        has_set2[p] = false;
    }
    if(addlz[p]) {
        apply_add2(2 * p, addlz[p], llen);
        apply_add2(2 * p + 1, addlz[p], rlen);
        addlz[p] = 0;
    }
}

void build2(int p, int l, int r) {
    has_set2[p] = false;
    addlz[p] = 0;
    if(l == r) {
        sum2[p] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build2(2 * p, l, mid);
    build2(2 * p + 1, mid + 1, r);
    sum2[p] = sum2[2 * p] + sum2[2 * p + 1];
}

void set2(int p, int l, int r, int ql, int qr, ll val) {
    if(ql <= l && r <= qr) {
        apply_set2(p, val, r - l + 1);
        return;
    }
    push_down2(p, l, r);
    int mid = (l + r) >> 1;
    if(ql <= mid)    set2(2 * p, l, mid, ql, qr, val);
    if(qr > mid)     set2(2 * p + 1, mid + 1, r, ql, qr, val);
    sum2[p] = sum2[2 * p] + sum2[2 * p + 1];
}

void add2(int p, int l, int r, int ql, int qr, ll val) {
    if(ql <= l && r <= qr) {
        apply_add2(p, val, r - l + 1);
        return;
    }
    push_down2(p, l, r);
    int mid = (l + r) >> 1;
    if(ql <= mid)    add2(2 * p, l, mid, ql, qr, val);
    if(qr > mid)     add2(2 * p + 1, mid + 1, r, ql, qr, val);
    sum2[p] = sum2[2 * p] + sum2[2 * p + 1];
}

ll query2(int p, int l, int r, int ql, int qr) {
    if(ql <= l && r <= qr)    return sum2[p];
    push_down2(p, l, r);
    int mid = (l + r) >> 1;
    ll res = 0;
    if(ql <= mid)    res += query2(2 * p, l, mid, ql, qr);
    if(qr > mid)     res += query2(2 * p + 1, mid + 1, r, ql, qr);
    return res;
}

//---------------- 5. 线段树二分 ----------------
//(1) 权值线段树(点值 0/1, sum 维护个数): 第 k 个 1 的位置
int seg_kth(int p, int l, int r, int k) {
    if(l == r)    return l;
    int mid = (l + r) >> 1;
    if(sum[2 * p] >= k)    return seg_kth(2 * p, l, mid, k);
    return seg_kth(2 * p + 1, mid + 1, r, k - sum[2 * p]);
}

//(2) 最大值线段树: 第一个 >= x 的位置(整棵树); 有 lazy 时先 push_down
int seg_first_ge(int p, int l, int r, ll x) {
    if(mx[p] < x)    return -1;
    if(l == r)    return l;
    int mid = (l + r) >> 1;
    if(mx[2 * p] >= x)    return seg_first_ge(2 * p, l, mid, x);
    return seg_first_ge(2 * p + 1, mid + 1, r, x);
}
