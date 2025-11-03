#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char name[50];
    int isFile;              // 0 for folder, 1 for file
    struct Node *child;      // pointer to first child
    struct Node *sibling;    // pointer to next sibling
} Node;

// Function to create a new node (file or folder)
Node* createNode(char name[], int isFile) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newNode->name, name);
    newNode->isFile = isFile;
    newNode->child = NULL;
    newNode->sibling = NULL;
    return newNode;
}

// Function to add a child node under a parent directory
void addChild(Node *parent, Node *child) {
    if (parent->child == NULL) {
        parent->child = child;
    } else {
        Node *temp = parent->child;
        while (temp->sibling != NULL) {
            temp = temp->sibling;
        }
        temp->sibling = child;
    }
}

// Function to display the hierarchy (tree view)
void display(Node *root, int depth) {
    if (root == NULL)
        return;

    // Indentation for hierarchy visualization
    for (int i = 0; i < depth; i++)
        printf("  ");

    // Print folder/file name
    if (root->isFile)
        printf("|-- %s\n", root->name);
    else
        printf("|-- %s/\n", root->name);

    // Recursively display children
    display(root->child, depth + 1);

    // Display siblings at the same level
    display(root->sibling, depth);
}

int main() {
    // Root directory
    Node *root = createNode("root", 0);

    // Create main folders
    Node *docs = createNode("Documents", 0);
    Node *pics = createNode("Pictures", 0);
    Node *music = createNode("Music", 0);

    // Add folders to root
    addChild(root, docs);
    addChild(root, pics);
    addChild(root, music);

    // Add files/subfolders under Documents
    addChild(docs, createNode("Resume.docx", 1));
    Node *project = createNode("Project", 0);
    addChild(docs, project);
    addChild(project, createNode("report.pdf", 1));

    // Add files under Pictures
    addChild(pics, createNode("photo1.jpg", 1));
    addChild(pics, createNode("photo2.png", 1));

    // Add files under Music
    addChild(music, createNode("song.mp3", 1));

    // Display the complete hierarchy
    printf("File System Hierarchy:\n");
    display(root, 0);

    return 0;
}
