#include <stdlib.h>

#define HASH_SIZE 32768
#define HASH_MASK 32767

typedef struct Node {
    int key;
    int val;
    struct Node* next;
} Node;

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    Node* table[HASH_SIZE] = {NULL};
    Node* pool = (Node*)malloc(numsSize * sizeof(Node));
    int pool_idx = 0;

    int* res = (int*)malloc(2 * sizeof(int));
    *returnSize = 2;

    for (int i = 0; i < numsSize; i++) {
        int comp = target - nums[i];
        unsigned int h = ((unsigned int)comp * 2654435761U) & HASH_MASK;
        
        for (Node* curr = table[h]; curr != NULL; curr = curr->next) {
            if (curr->key == comp) {
                res[0] = curr->val;
                res[1] = i;
                free(pool);
                return res;
            }
        }

        unsigned int ins_h = ((unsigned int)nums[i] * 2654435761U) & HASH_MASK;
        Node* new_node = &pool[pool_idx++];
        new_node->key = nums[i];
        new_node->val = i;
        new_node->next = table[ins_h];
        table[ins_h] = new_node;
    }

    free(pool);
    return res;
}