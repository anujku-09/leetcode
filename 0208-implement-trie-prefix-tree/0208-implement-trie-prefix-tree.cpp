class Trie {
    struct Node {
        Node* nxt[26] = {};
        bool isEnd = false;
    };
    Node* root;

public:
    Trie() {
        root = new Node();
    }
    
    void insert(string word) {
        Node* curr = root;
        for(char c : word) {
            int idx = c - 'a';
            if(!curr->nxt[idx])
                curr->nxt[idx] = new Node();
            curr = curr->nxt[idx];
        }
        curr->isEnd = true;
    }
    
    bool search(string word) {
        Node* curr = root;
        for(char c : word) {
            int idx = c - 'a';
            if(!curr->nxt[idx])
                return false;
            curr = curr->nxt[idx];
        }
        return curr->isEnd;
    }
    
    bool startsWith(string prefix) {
        Node* curr = root;
        for(char c : prefix) {
            int idx = c - 'a';
            if(!curr->nxt[idx])
                return false;
            curr = curr->nxt[idx];
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */