#include <bits/stdc++.h>
using namespace std;

class node {
public:
    node* left;
    node* right;
    char data;
    int freq;

    node(char data, int freq) {
        this->data = data;
        this->freq = freq;
        this->left = NULL;
        this->right = NULL;
    }
};

class comp {
public:
    bool operator()(node* a, node* b) {
        if(a->freq == b->freq){
            return a->data > b->data;
        }
        return a->freq > b->freq;
    }
};

class haffman {
    node* root = NULL;
    unordered_map<char, string> haffman_codes;

public:
    void built_tree(string text) {
        unordered_map<char, int> mp;
        for (auto ch : text) mp[ch]++;

        priority_queue<node*, vector<node*>, comp> pq;
        for (auto it : mp)
            pq.push(new node(it.first, it.second));

        if (pq.empty()) {
            cout << "Empty string!" << endl;
            return;
        }

        while (pq.size() > 1) {
            node* l = pq.top(); pq.pop();
            node* r = pq.top(); pq.pop();
            node* parent = new node('\0', l->freq + r->freq);
            parent->left = l;
            parent->right = r;
            pq.push(parent);
        }

        root = pq.top();
        generatecode(root, "");
    }

    void generatecode(node* root, string code) {
        if (!root) return;

        if (!root->left && !root->right) {
            haffman_codes[root->data] = (code == "" ? "0" : code);
            return;
        }

        generatecode(root->left, code + "0");
        generatecode(root->right, code + "1");
    }

    string encode(string text) {
        string ans;
        for (char ch : text) ans += haffman_codes[ch];
        return ans;
    }

    string decode(string text) {
        string ans;
        node* temp = root;
        for (char bit : text) {
            temp = (bit == '0') ? temp->left : temp->right;
            if (!temp->left && !temp->right) {
                ans += temp->data;
                temp = root;
            }
        }
        return ans;
    }

    void printcodes() {
        for (auto it : haffman_codes) {
            if (it.first == ' ')
                cout << "SPACE : " << it.second << endl;
            else
                cout << it.first << " : " << it.second << endl;
        }
    }
};

int main() {
    string input;
    cout << "Enter string : ";
    getline(cin, input);

    haffman h;
    h.built_tree(input);

    cout << "\nHuffman Table:\n";
    h.printcodes();

    string encoded = h.encode(input);
    cout << "\nEncoded: " << encoded << endl;

    string decoded = h.decode(encoded);
    cout << "Decoded: " << decoded << endl;

    return 0;
}
