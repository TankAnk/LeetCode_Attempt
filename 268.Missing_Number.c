int missingNumber(int *nums, int numsSize)
{
  /*
  Sum of a consecutive number sequence:
  (last number + first number) * total number count / 2
  */
  int result = numsSize * (numsSize + 1) / 2;
  for (int i = 0; i < numsSize; i++)
    result -= nums[i];

  return result;
}
