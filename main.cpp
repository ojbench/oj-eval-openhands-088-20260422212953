#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long val;
    Node* next;
    Node(long long v) : val(v), next(nullptr) {}
};

static inline unsigned long long highest_power_of_two_leq(unsigned long long n) {
    if (n == 0) return 0ULL;
    unsigned long long p = 1ULL;
    while ((p << 1) > 0 && (p << 1) <= n) p <<= 1;
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unsigned long long id, n;
    if (!(cin >> id >> n)) return 0;

    if (id == 1ULL) {
        if (n == 0ULL) return 0; // no output
        // Build linked list 1..n
        Node* head = new Node(1);
        Node* tail = head;
        for (unsigned long long i = 2; i <= n; ++i) {
            tail->next = new Node((long long)i);
            tail = tail->next;
        }
        // Perform n-1 rounds
        for (unsigned long long round = 1; round <= n - 1; ++round) {
            // Step 1: move first to end
            Node* first = head;
            head = head->next;
            tail->next = first;
            tail = first;
            tail->next = nullptr;
            // Step 2: discard current head
            Node* toDelete = head;
            head = head->next;
            delete toDelete;
            // Output current top
            cout << head->val << '\n';
        }
        // Free the last remaining node
        delete head;
    } else {
        // Subtask 2: compute directly for the variant:
        // After repeatedly moving top to bottom and discarding the new top,
        // the last remaining card index is 2*(n - 2^floor(log2 n)) + 1.
        unsigned long long n64 = n;
        if (n64 == 0ULL) {
            cout << 0 << '\n';
            return 0;
        }
        unsigned long long p = highest_power_of_two_leq(n64);
        unsigned long long ans = 2ULL * (n64 - p) + 1ULL;
        cout << ans << '\n';
    }
    return 0;
}
