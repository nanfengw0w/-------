#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, op;
    long long k;
    cin >> n >> k >> op;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(a.begin(), a.end());

    vector<vector<long long>> groups;

    if (op == 0) {
        // op = 0：只可能有 1 个组或 2 个组，直接交替放（45分）
        unordered_map<long long, int> pos; // pos[x] = g 表示“数字 x 已经被分到了第 g 组
        for (int i = 0; i < n; ++i) {
            int g = 0;
            if (a[i] % k == 0 && pos.count(a[i] / k)) {
                g = 1 - pos[a[i] / k]; // 和 a[i]/k 错开
            }
            if (groups.size() <= g) groups.resize(g + 1);
            groups[g].push_back(a[i]);
            pos[a[i]] = g;
        }
    } else {
        // op = 1：O(n^2) 暴力试探每个组能不能放（稳拿 30 分）
        for (int i = 0; i < n; ++i) {
            bool placed = false;
            for (int g = 0; g < groups.size(); ++g) {
                bool ok = true;
                // 倒着检查组里的数，一旦 a[i] / y > k 说明后面更小的 y 商更大，可以直接 break 加速
                for (int j = groups[g].size() - 1; j >= 0; --j) {
                    long long div = a[i] / groups[g][j];
                    if (div == k) {
                        ok = false;
                        break;
                    }
                    if (div > k) break; // 小剪枝：如果随机数多，说不定能多蹭点分
                }
                if (ok) {
                    groups[g].push_back(a[i]);
                    placed = true;
                    break;
                }
            }
            // 所有组都冲突，新开一组
            if (!placed) {
                groups.push_back({a[i]});
            }
        }
    }

    // 输出结果
    cout << groups.size() << '\n';
    for (int i = 0; i < (int)groups.size(); ++i) {
        cout << groups[i].size();
        for (long long x : groups[i]) cout << ' ' << x;
        cout << '\n';
    }
    return 0;
}