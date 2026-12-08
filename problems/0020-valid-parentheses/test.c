#include "lc.h"
#include "solution.c"

/* reference: keep deleting adjacent matched pairs until nothing changes;
   a different algorithm from the stack scan, O(n^2) */
static bool model(const char *s) {
    static char b[10001];
    int n = (int)strlen(s);
    memcpy(b, s, (size_t)n + 1);
    bool changed = true;
    while (changed) {
        changed = false;
        int w = 0;
        for (int i = 0; i < n; i++) {
            if (w > 0 && ((b[w - 1] == '(' && b[i] == ')') ||
                          (b[w - 1] == '[' && b[i] == ']') ||
                          (b[w - 1] == '{' && b[i] == '}'))) {
                w--;
                changed = true;
            } else {
                b[w++] = b[i];
            }
        }
        n = w;
    }
    return n == 0;
}

/* a random balanced string of length 2*pairs */
static void balanced(char *out, int pairs) {
    static const char open[] = "([{", close[] = ")]}";
    static int st[5000];
    int top = 0, used = 0, len = 0;
    while (len < 2 * pairs) {
        if (used < pairs && (top == 0 || rng_next() & 1)) {
            int t = (int)rng_range(0, 2);
            st[top++] = t;
            out[len++] = open[t];
            used++;
        } else {
            out[len++] = close[st[--top]];
        }
    }
    out[len] = '\0';
}

static void run(const char *s) { CHECK(isValid((char *)s) == model(s)); }

int main(void) {
    lc_case = "examples";
    CHECK(isValid("()") == true);
    CHECK(isValid("()[]{}") == true);
    CHECK(isValid("(]") == false);
    CHECK(isValid("([])") == true);
    CHECK(isValid("([)]") == false);

    /* constraints: 1 <= length <= 1e4, only ()[]{} */
    static char s[10001];
    lc_case = "single close";  run(")");
    lc_case = "single open";   run("(");
    lc_case = "1e4 opens";     memset(s, '{', 10000); s[10000] = 0; run(s);
    lc_case = "max balanced";  rng_seed(1); balanced(s, 5000); CHECK(isValid(s));

    int R = 20000;
    lc_case = "random";
    for (int r = 0; r < R; r++) {
        rng_seed(0x20u + (uint64_t)r);
        int len = (int)rng_range(1, r % 500 ? 40 : 10000);
        if (r % 2) {
            /* balanced, then maybe flip one character */
            balanced(s, (len + 1) / 2);
            len = (int)strlen(s);
            if (r % 4 == 1) s[rng_range(0, len - 1)] = "()[]{}"[rng_range(0, 5)];
        } else {
            for (int i = 0; i < len; i++) s[i] = "()[]{}"[rng_range(0, 5)];
            s[len] = '\0';
        }
        run(s);
    }
    report("0020 valid-parentheses", 5, 4, R);
    return 0;
}
