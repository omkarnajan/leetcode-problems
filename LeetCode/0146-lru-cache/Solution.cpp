class LRUCache {

    class Node{
        public:
            int key;
            int value;

            Node* prev;
            Node* next;

            Node(int key, int value){
                this->key = key;
                this->value = value;

                this->prev = nullptr;
                this->next = nullptr;
            }
    };

    Node* head = new Node(-1, -1);
    Node* tail = new Node(-1, -1);

    int cap;
    unordered_map<int, Node*> mp;

    void addNode(Node* newNode){
        Node* temp = head->next;
        newNode->next = temp;
        newNode->prev = head;
        head->next = newNode;
        temp->prev = newNode;
    }

    void deleteNode(Node* delNode){
        Node* delPrev = delNode->prev;
        Node* delNext = delNode->next;
        delPrev->next = delNext;
        delNext->prev = delPrev;
    }

public:
    LRUCache(int capacity) {
        cap = capacity;
        
        // Start a DLL
        head->next = tail;
        tail->prev = head;
    }
    
    int get(int key) {
        // check if present in Map
        if(mp.find(key) != mp.end()){
            Node* resNode = mp[key];
            mp.erase(key); // remove from map. 
            deleteNode(resNode); // delete from curr position
            addNode(resNode); // add after head as recently used
            mp[key]=head->next; // insert it in map
            return resNode->value;
        }
        return -1;
        
    }
    
    void put(int key, int value) {
        if(mp.find(key)!=mp.end()){
            Node* temp = mp[key];
            deleteNode(temp);
            mp.erase(key);
        }
        if(cap == mp.size()){
            Node* temp = tail->prev;
            deleteNode(temp);
            mp.erase(temp->key);
        }

        Node* newNode = new Node(key, value);
        addNode(newNode);
        mp[key] = newNode;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */