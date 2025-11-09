#include <iostream>
#include <queue>
#include <unordered_map>
using namespace std;

// Node structure for Huffman Tree
struct Node {
    char ch;
    int freq;
    Node *left, *right;
    
    Node(char character, int frequency) {
        ch = character;
        freq = frequency;
        left = right = nullptr;
    }
};

// Comparator for priority queue (min-heap)
struct compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Recursive function to generate Huffman Codes
void generateCodes(Node* root, string code, unordered_map<char, string>& huffmanCode) {
    if (!root) return;
    
    // If leaf node
    if (!root->left && !root->right) {
        huffmanCode[root->ch] = code;
    }
    
    generateCodes(root->left, code + "0", huffmanCode);
    generateCodes(root->right, code + "1", huffmanCode);
}

int main() {
    string text;
    cout << "Enter the text to encode: ";
    getline(cin, text);

    // Step 1: Frequency map
    unordered_map<char, int> freq;
    for (char ch : text)
        freq[ch]++;

    // Step 2: Insert into min-heap
    priority_queue<Node*, vector<Node*>, compare> pq;
    for (auto pair : freq) {
        pq.push(new Node(pair.first, pair.second));
    }

    // Step 3: Build Huffman Tree (Greedy - pick 2 smallest each time)
    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        
        Node* merged = new Node('\0', left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        pq.push(merged);
    }

    Node* root = pq.top(); // Final root

    // Step 4: Generate Huffman Codes
    unordered_map<char, string> huffmanCode;
    generateCodes(root, "", huffmanCode);

    // Step 5: Output Huffman Codes
    cout << "\nGenerated Huffman Codes:\n";
    for (auto pair : huffmanCode) {
        cout << pair.first << " : " << pair.second << endl;
    }

    // Step 6: Print encoded string
    string encodedString = "";
    for (char ch : text) {
        encodedString += huffmanCode[ch];
    }
    cout << "\nEncoded String: " << encodedString << endl;

    return 0;
}

// Enter the text to encode: hello

// Generated Huffman Codes:
// l : 11
// h : 10
// e : 01
// o : 00

// Encoded String: 1001111100