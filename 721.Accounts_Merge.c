// Max 1000 accounts and max 10 emails/account.
// Max 10000 unique emails.
// 20011 is a prime number larger than 2 * 10000.
#define MAX_EMAILS 10000
#define MAX_SIZE 20011

typedef struct Entry
{
  char *email;
  int uf_idx;
} Entry;

// djb2 hash function for string.
unsigned long hash(const char *str)
{
  unsigned long hash = 5381;
  int c;

  while ((c = (unsigned char)*str++))
    hash = hash * 33 + c;

  return hash;
}

// Find the corresponding index of this email in the Union-Find array.
// This assumes the input mail is guaranteed to exist in the hash table.
int get_uf_idx(Entry *table, char *mail)
{
  int hash_idx = hash(mail) % MAX_SIZE;

  while (strcmp(table[hash_idx].email, mail) != 0)
    hash_idx = (hash_idx + 1) % MAX_SIZE;

  return table[hash_idx].uf_idx;
}

int find(int *representatives, int i)
{
  if (representatives[i] != i)
    representatives[i] = find(representatives, representatives[i]);

  return representatives[i];
}

void unite(int *representatives, int i, int j)
{
  int rep1 = find(representatives, i);
  int rep2 = find(representatives, j);

  if (rep1 != rep2)
    representatives[rep1] = rep2;
}

// Compare two strings for qsort().
int cmp_strings(const void *a, const void *b)
{
  char *str1 = *(char **)a;
  char *str2 = *(char **)b;

  return strcmp(str1, str2);
}

char ***accountsMerge(char ***accounts, int accountsSize, int *accountsColSize, int *returnSize, int **returnColumnSizes)
{
  *returnSize = 0;
  char ***result = malloc(accountsSize * sizeof(*result));
  *returnColumnSizes = malloc(accountsSize * sizeof(**returnColumnSizes));

  // The hash table.
  Entry table[MAX_SIZE] = {0};

  // Store unique emails and their corresponding account names.
  char *emails[MAX_EMAILS];
  char *names[MAX_EMAILS];
  int emails_size = 0;

  // Representatives array (We will perform Union-Find on this array).
  int representatives[MAX_EMAILS];

  // group_sizes[i] = how many emails belong to representative i.
  int group_sizes[MAX_EMAILS] = {0};

  // 1. Register every unique email.
  // Loop all the accounts and for each email.
  for (int i = 0; i < accountsSize; i++)
  {
    for (int mail = 1; mail < accountsColSize[i]; mail++)
    {
      // This is the index of the email in the HASH TABLE,
      // not the Union-Find array.
      int hash_idx = hash(accounts[i][mail]) % MAX_SIZE;

      /*
        Linear probing, loop stops when either:
        - This slot is empty OR
        - This slot has the same email as the current email.
      */
      while (table[hash_idx].email &&
             strcmp(table[hash_idx].email, accounts[i][mail]) != 0)
      {
        hash_idx = (hash_idx + 1) % MAX_SIZE;
      }

      // If this slot in the table is empty, register it.
      if (!table[hash_idx].email)
      {
        // Register on the hash table.
        table[hash_idx].email = accounts[i][mail];
        table[hash_idx].uf_idx = emails_size;

        // Register on the emails array.
        emails[emails_size] = accounts[i][mail];

        // Register the corresponding account name.
        names[emails_size] = accounts[i][0];

        // Initialize the Union-Find node.
        representatives[emails_size] = emails_size;

        emails_size++;
      }

      // If this slot has the exact same email, do nothing.
    }
  }

  // 2. Union emails belonging to the same account.
  // Loop the accounts again.
  for (int i = 0; i < accountsSize; i++)
  {
    // Find uf_idx for the first email.
    int first_idx = get_uf_idx(table, accounts[i][1]);

    // Union the first email with every other email in this account.
    for (int mail = 2; mail < accountsColSize[i]; mail++)
    {
      int idx = get_uf_idx(table, accounts[i][mail]);
      unite(representatives, first_idx, idx);
    }
  }

  // 3. Reconstruct the result.
  // Find the representative of each email and count group sizes.
  for (int i = 0; i < emails_size; i++)
  {
    int rep = find(representatives, i);
    group_sizes[rep]++;
  }

  // Translte Union-Find representative index into a result row index.
  int group_indices[MAX_EMAILS];
  memset(group_indices, -1, MAX_EMAILS * sizeof(*group_indices));

  // Tracks the next available slot in each group's result array.
  int positions[MAX_EMAILS];
  memset(positions, 0, MAX_EMAILS * sizeof(*positions));

  for (int i = 0; i < emails_size; i++)
  {
    if (group_sizes[i] > 0)
    {
      // +1 because position 0 stores the account name.
      result[*returnSize] = malloc((group_sizes[i] + 1) * sizeof(**result));
      (*returnColumnSizes)[*returnSize] = group_sizes[i] + 1;

      // Map this representative to its result index.
      group_indices[i] = *returnSize;

      (*returnSize)++;
    }
  }

  for (int i = 0; i < emails_size; i++)
  {
    int rep = find(representatives, i);
    int group_idx = group_indices[rep];

    // Position 0 stores the account name.
    result[group_idx][0] = names[i];

    // Insert the email.
    result[group_idx][++positions[rep]] = emails[i];
  }

  for (int i = 0; i < *returnSize; i++)
    qsort(result[i] + 1, (*returnColumnSizes)[i] - 1, sizeof(**result), cmp_strings);

  return result;
}
