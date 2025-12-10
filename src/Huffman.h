#include <string>          
#include <queue>           
#include <unordered_map>  

using namespace std;

struct Node {
    char ch;      
    int freq;      
    Node *left;    
    Node *right;   

    Node(char c, int f, Node* l = nullptr, Node* r = nullptr)
        : ch(c), freq(f), left(l), right(r) {}
    
    ~Node() {
        delete left;   
        delete right;  
    }
};

struct CompareNode {
   
    
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

class Huffman {
private:
   
    Node* root = nullptr;
    
    unordered_map<char, string> codes;

    void buildHuffmanTree(const unordered_map<char, int>& freq_map);
    
    void generateCodes(Node* root, const string& str);
    
public:
   
    string encode(const string& data, unordered_map<char, string>& huffman_codes);
    string decode(const string& encoded_data, const unordered_map<char, string>& huffman_codes);
};
