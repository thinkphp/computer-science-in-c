#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {

	int val;
	struct Node *left, 
	            *right;

} Node;

int pathTo( Node *root, int target, Node *path[], int depth ) {

    if(!root) {

    	return -1;
    }

    path[ depth ] = root;

    if(target == root->val) return depth + 1;

    if(target < root->val) {

    	return pathTo(root->left, target, path, depth + 1);

    } else {

        return pathTo(root->right, target, path, depth + 1);
    }

}

int pathBetween( Node *root, int p, int q, Node *result[] ) {

    Node *pathP[1000], 

         *pathQ[1000];

         int lenP = pathTo(root, p, pathP, 0);

         int lenQ = pathTo(root, q, pathQ, 0);

         if(lenP == -1 || lenQ == -1) return -1; //un nod nu exista in arbore

         int i = 0;

         while(i < lenP && i < lenQ && pathP[i] == pathQ[i]) i++;

         int LCAId = i - 1;

         int k = 0;

         //de la p la LCA mers inverse

         for(int i = lenP - 1; i >= LCAId; i--) {

         	result[k++] = pathP[i];
         }

         //de la sarind LCA la q mers normal
         for(int i = LCAId + 1; i < lenQ; i++) {

         	result[k++] = pathQ[i];
         }

         return k;
 
}

Node *newNode( int val ) {

     Node *n = ( Node* )malloc( sizeof(Node) );

     if( !n ) {

     	 perror("Failed Allocation");
     	
     	 exit(EXIT_FAILURE);
     }

     n->val = val;
     n->left = NULL;
     n->right = NULL;

     return n;
}


  /* 
    Binary Search Tree 
              8
             / \
            3   10
           / \    \
          1   6    14
             / \   /
            4   7 13          
  */

int main(int argc, char const *argv[])
{
	Node *root = newNode(8);
	root->left = newNode(3);
	root->right = newNode(10);
    root->left->left = newNode(1);
    root->left->right = newNode(6);
    root->right->right = newNode(14);
    root->left->right->left = newNode(4);
    root->left->right->right = newNode(7);
    root->right->right->left = newNode(13);

    Node *result[1000];

    int len = pathBetween(root, 4, 13, result);

    if(len == -1) {
    	printf("Unul din noduri nu exista in BST!");
    	return 0;
    }

    printf("Drumul de la 4 -> 13: ");

    for(int i = 0; i < len; ++i) {
    	
    	printf("%d%s", result[i]->val, i + 1 < len ? " -> ": "\n");
    }
 
	return 0;
}
