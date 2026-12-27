def baseless(n):
    """All baseless numbers in base n (exhaustive; exact integer arithmetic).
    Digits are never 0 (a zero digit makes f(a) < a), and there are at most dmax digits.
    Depth-first over digit prefixes. A branch is cut when no choice of the remaining m digits
    (product P) can satisfy F*P + f(rest) = V*n^m + value(rest), using
    P <= f(rest) <= P*(m+n-2) and R(m) <= value(rest) <= n^m - 1."""
    if n < 3:
        return []
    c = n - 1

    def dmax():
        d, last = 1, 1
        while True:
            if sum(c**j for j in range(2, d + 2)) >= (n**d - 1) // c:
                last = d
            elif d >= 3:
                return last
            d += 1

    D, out = dmax(), []
    B = [n**m for m in range(D + 1)]
    R = [(n**m - 1) // c for m in range(D + 1)]       # value of m ones
    G = [sum(c**j for j in range(2, m + 2)) for m in range(D + 1)]  # f of m digits c
    C = [c**m for m in range(D + 1)]

    def ok(m, F, V):
        if m == 0:
            return F == V
        A = V * B[m]
        if A + R[m] > F * C[m] + G[m]:
            return False
        lo = -(-(A + R[m]) // (F + m + c - 1))
        hi = (A + B[m] - 1) // (F + 1)
        return lo <= hi

    def dfs(m, F, V):
        if m == 0:
            if F == V and V > 1:
                out.append(V)
            return
        for x in range(1, n):
            F2, V2 = (F + x) * x, V * n + x
            if ok(m - 1, F2, V2):
                dfs(m - 1, F2, V2)

    for L in range(1, D + 1):
        dfs(L, 0, 0)
    return sorted(out)


if __name__ == "__main__":
    import sys
    for n in range(2, int(sys.argv[1]) + 1 if len(sys.argv) > 1 else 14):
        s = baseless(n)
        print(n, len(s), max(s) if s else 0, s)
