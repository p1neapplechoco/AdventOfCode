import sys


def max_joltage(bank: str, depth: int = 12):
    dp = {}

    def helper(bank, depth):
        if len(bank) == 0 or depth > len(bank) or depth == 0:
            return ""

        if (bank, depth) in dp:
            return dp[(bank, depth)]

        dp[(bank, depth)] = max(
            bank[0] + helper(bank[1:], depth - 1), (helper(bank[1:], depth))
        )

        return dp[(bank, depth)]

    return int(helper(bank, depth))

if __name__ == "__main__":
    banks = [line.strip() for line in sys.stdin]
    for depth in (2, 12):
        print(sum(max_joltage(bank, depth) for bank in banks))
