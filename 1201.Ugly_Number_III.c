long long gcd(long long a, long long b)
{
  return b == 0 ? a : gcd(b, a % b);
}

long long lcm(long long a, long long b)
{
  return a / gcd(a, b) * b;
}

// Count positive integers <= n divisible by a, b, or c.
long long ugly_numbers(long long n, long long a, long long b, long long c, long long ab, long long ac, long long bc, long long abc)
{
  return n / a + n / b + n / c
    - n / ab - n / ac - n / bc
    + n / abc;
}

int nthUglyNumber(int n, int a, int b, int c)
{
  long long left = 1;
  long long right = 2000000000LL;
  long long ab = lcm(a, b);
  long long ac = lcm(a, c);
  long long bc = lcm(b, c);
  long long abc = lcm(ab, c);

  while (left < right)
  {
    long long mid = left + (right - left) / 2;

    if (ugly_numbers(mid, a, b, c, ab, ac, bc, abc) >= n)
      right = mid;
    else
      left = mid + 1;
  }

  return (int)left;
}
