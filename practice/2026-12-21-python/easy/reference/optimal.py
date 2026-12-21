def first_free(badges: list[int]) -> int:
    n = len(badges)
    reserved = {x for x in badges if 1 <= x <= n}
    for x in range(1, n + 1):
        if x not in reserved:
            return x
    return n + 1
