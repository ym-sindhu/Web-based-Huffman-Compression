#include "Huffman.h"
#include <algorithm>  
#include <iostream>   
#include <vector>     

using namespace std;

void Huffman::buildHuffmanTree(const unordered_map<char, int>& freq_map) {
   
    priority_queue<Node*, vector<Node*>, CompareNode> pq;
 
    for (auto const& [key, val] : freq_map) {
        
        pq.push(new Node(key, val));
    }

    
    while (pq.size() > 1) {
       
        Node* left = pq.top();  
        pq.pop();               
        
        Node* right = pq.top(); 
        pq.pop();                
        
        
        Node* parent = new Node('\0', left->freq + right->freq, left, right);
        
        pq.push(parent);
    }
    
    root = pq.top(); 
    pq.pop();        
}

void Huffman::generateCodes(Node* node, const string& code) {
   
    if (!node) return;

    if (node->left == nullptr && node->right == nullptr) {
        
        codes[node->ch] = code;
        return; 
    }

    
    generateCodes(node->left, code + "0");
    
    generateCodes(node->right, code + "1");
}


string Huffman::encode(const string& data, unordered_map<char, string>& huffman_codes) {
    
    unordered_map<char, int> freq_map;
    
    for (char ch : data) {
        freq_map[ch]++; 
    }

    buildHuffmanTree(freq_map);
    
    generateCodes(root, "");
    
    huffman_codes = codes;

    string encoded_string = ""; 
    
    for (char ch : data) {
       
        encoded_string += codes[ch];
    }
    
    return encoded_string;
}

string Huffman::decode(const string& encoded_data, const unordered_map<char, string>& huffman_codes) {
    
    
    string decoded_text = "";
    
    
    string current_code = "";
    
    
    unordered_map<string, char> reverse_codes;
    
    
    for (const auto& pair : huffman_codes) {
        
        reverse_codes[pair.second] = pair.first;
    }
    
    for (char bit : encoded_data) {
       
        
        current_code += bit;
        
        if (reverse_codes.count(current_code)) {
           
            decoded_text += reverse_codes[current_code];
            
            current_code = "";
        }
    }

    delete root;
    root = nullptr;
    
    return decoded_text;
}