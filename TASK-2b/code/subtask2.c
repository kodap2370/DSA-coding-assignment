#include "stdio.h"
#include "stdlib.h"
#include "stdbool.h"


#define STATE_UNCOVERED 0
#define STATE_COVERED_NO_DEVICE 1
#define STATE_HAS_DEVICE 2


typedef struct TreeNode {
    struct TreeNode* left_child;
    struct TreeNode* right_child;
} TreeNode;


TreeNode* initNode() {
    TreeNode* nNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (nNode == NULL) {
        fprintf(stderr, "Fatal: Memory allocation failed\n");
        exit(1);
    }
    nNode->left_child = NULL;
    nNode->right_child = NULL;
    return nNode;
}


TreeNode* buildTreeFromLevelOrder(int* arr, int size) {
    if (size == 0 || arr[0] == 0) return NULL;
    
    TreeNode* bfsQueue[size];
    int qFront = 0;
    int qRear = 0;
    
    TreeNode* rootNode = initNode();
    bfsQueue[qRear++] = rootNode;
    
    int i = 1;
    while (qFront != qRear && i < size) {
        TreeNode* currentNode = bfsQueue[qFront++];
        
        if (i < size && arr[i++] == 1) {
            currentNode->left_child = initNode();
            bfsQueue[qRear++] = currentNode->left_child;
        }
        
        if (i < size && arr[i++] == 1) {
            currentNode->right_child = initNode();
            bfsQueue[qRear++] = currentNode->right_child;
        }
    }
    return rootNode;
}


void clearTree(TreeNode* node) {
    if (node == NULL) {
        return;
    }
    clearTree(node->left_child);
    clearTree(node->right_child);
    free(node);
}

int calculateMinCover(TreeNode* node, int* totalDevices) {
    if (node == NULL) {
        return STATE_COVERED_NO_DEVICE;
    }

    int leftState = calculateMinCover(node->left_child, totalDevices);
    int rightState = calculateMinCover(node->right_child, totalDevices);
    
    if (leftState == STATE_UNCOVERED || rightState == STATE_UNCOVERED) {
        (*totalDevices)++;
        return STATE_HAS_DEVICE;
    }
    
    if (leftState == STATE_HAS_DEVICE || rightState == STATE_HAS_DEVICE) {
        return STATE_COVERED_NO_DEVICE;
    }

    return STATE_UNCOVERED;
}   


int countExternalXorPairs(int requiredPrimes, int min_val, int max_val) {
    if (requiredPrimes < 2) {
        return 0; 
    }

    int* primeList = (int*)malloc(sizeof(int) * requiredPrimes);
    if (primeList == NULL) {
        fprintf(stderr, "Failed to allocate memory for prime list\n");
        exit(1);
    }

    int primesFound = 0;
    int currentNum = 2;
      
    while (primesFound < requiredPrimes) {
        bool is_prime_flag = true;
        for (int i = 2; i * i <= currentNum; i++) {
            if (currentNum % i == 0) {
                is_prime_flag = false;
                break;
            }
        }
        
        if (is_prime_flag) {
            primeList[primesFound] = currentNum;
            primesFound++;
        }
        currentNum++;
    }
    
    int outside_range_count = 0;
    

    for (int i = 0; i < requiredPrimes; i++) {
        for (int j = i + 1; j < requiredPrimes; j++) {
            int xorResult = primeList[i] ^ primeList[j];
            
            if (xorResult < min_val || xorResult > max_val) {
                outside_range_count++;
            }
        }
    }
    
    free(primeList); 
    return outside_range_count;
}

int main() {
    int n;
    printf("Enter length of array (n): ");
    scanf("%d", &n);

    int* data = (int*)malloc(sizeof(int) * n);
    if (data == NULL) {
         fprintf(stderr, "Failed to allocate memory for array\n");
         return 1;
    }

    printf("Enter the level order: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", data + i);
    }
    
    int l_bound, r_bound;
    printf("Enter l and r boundary values: ");
    scanf("%d %d", &l_bound, &r_bound); 

    TreeNode* root = buildTreeFromLevelOrder(data, n);

    int minDevices = 0;
    int finalRootState = calculateMinCover(root, &minDevices);
    
    if (finalRootState == STATE_UNCOVERED) {
        minDevices++;
    }

    printf("MIN NO OF PHONES:%d\n", minDevices);

    int externalPairs = countExternalXorPairs(minDevices, l_bound, r_bound);
    printf("The number of pairs outside the network range [%d, %d]: %d\n", l_bound, r_bound, externalPairs);
    
    clearTree(root);
    free(data);
    
    return 0;
}