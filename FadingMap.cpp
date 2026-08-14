#include <bits/stdc++.h>
#include <windows.h>
using namespace std ;
template <typename Key>
class HashMap{
    private :
    struct Entry{
        Key key ;
        int heapIndex ;
        bool Used = false ;
    } ;
    vector<vector<Entry>> buckets ;
    int counter = 0 ;
    int getSize(){
        return counter ;
    }
    public :
    HashMap(int Buckets = 16){
        buckets.assign(Buckets, {}) ;
    }
    int HashKey(const Key& k){
        return hash<Key>{}(k) ;
    }
    int bucketIndex(const Key& k){
        return (HashKey(k) % buckets.size()) ;
    }
    void reHash(){
        double number = ((double) counter / buckets.size()) ;
        if(number > 0.75){
            vector<vector<Entry>> LastEntry = move(buckets) ;
            buckets.assign(LastEntry.size() * 2, {}) ;
            counter = 0 ;
            for(auto& chain : LastEntry){
                for(auto& entry : chain){
                    if(entry.Used){
                        Update(entry.key, entry.heapIndex) ;
                    }
                }
            }
        }
    }
    void Update(const Key& k, int HeapIndex){
        int bIndex = bucketIndex(k) ;
        for(auto& entry : buckets[bIndex]){
            if(entry.Used && entry.key == k){
                entry.heapIndex = HeapIndex ;
                return ;
            }
        }
        buckets[bIndex].push_back(Entry{k, HeapIndex, true}) ;
        counter++ ;
        reHash() ;
    }
    bool Exist(const Key& k, int& outHeapIndex){
        int bIndex = bucketIndex(k) ;
        for(const auto& entry : buckets[bIndex]){
            if(entry.Used && entry.key == k){
                outHeapIndex = entry.heapIndex ;
                return true ;
            }
        }
        return false ;
    }
    void Delete(const Key& k){
        int bIndex = bucketIndex(k) ;
        auto& chain = buckets[bIndex] ;
        for(auto& entry : chain){
            if(entry.Used && entry.key == k){
                entry.Used = false ;
                counter-- ;
                return ;
            }
        }
    }

} ;
template <typename Key>
class MaxHeap{
    public :
    struct Node{
        Key key ;
        int StoredWeight ;
    } ;
    vector<Node> data ;
    HashMap<Key>* indexMap ;
    const int* OffsetPointer ;
    public :
    MaxHeap(HashMap<Key>* indexMap, const int* OffsetPointer){
        this->indexMap = indexMap ;
        this->OffsetPointer = OffsetPointer ;
    }
    int getSize(){
        return data.size() ;
    }
    bool isEmpty(){
        return (data.empty()) ;
    }
    Node& top(){
        return (data[0]) ;
    }
    int OrginalWeight(int index){
        return (data[index].StoredWeight - *OffsetPointer) ;
    }
    void swapNodes(int i, int j){
        swap(data[i], data[j]) ;
        indexMap->Update(data[i].key, i) ;
        indexMap->Update(data[j].key, j) ;
    }
    void BubbleUp(int i){
        if(i <= 0){
            return ;
        }
        int j = (i - 1) / 2 ;
        if(data[i].StoredWeight > data[j].StoredWeight){
            swapNodes(i, j) ;
            BubbleUp(j) ;
        }
    }
    void BubbleDown(int i){
        int n = data.size() ;
        if(2 * i + 1 >= n){
            return ;
        }
        int child = 2 * i + 1 ;
        if(child + 1 < n && data[child + 1].StoredWeight > data[child].StoredWeight){
            child = child + 1 ;
        }
        if(data[i].StoredWeight < data[child].StoredWeight){
            swapNodes(i, child) ;
            BubbleDown(child) ;
        }
    }
    void push(const Key& k, int StoredWeight){
        data.push_back(Node{k, StoredWeight}) ;
        int index = data.size() - 1 ;
        indexMap->Update(k, index) ;
        BubbleUp(index) ;
    }
    void UpdateWeight(int index, int newStoredWeight){
        int Last = data[index].StoredWeight ;
        data[index].StoredWeight = newStoredWeight ;
        if(newStoredWeight > Last){
            BubbleUp(index) ;
        }
        else{
            BubbleDown(index) ;
        }
    }
    void Remove(int index){
        int LastIndex = data.size() - 1 ;
        indexMap->Delete(data[index].key) ;
        if(index != LastIndex){
            data[index] = data[LastIndex] ;
            data.pop_back() ;
            indexMap->Update(data[index].key, index) ;
            BubbleDown(index) ;
            BubbleUp(index) ;
        }
        else{
            data.pop_back() ;
        }
    }
} ;
template <typename Key>
class FadingMap{
    private :
    HashMap<Key> keyIndex ;
    MaxHeap<Key> heap ;
    int Offset = 0 ;
    void LazyDeletion(){
        while(!heap.isEmpty() && heap.OrginalWeight(0) <= 0){
            heap.Remove(0) ;
        }
    }
    public :
    FadingMap():keyIndex(16), heap(&keyIndex, &Offset){} ;
    void Insert(const Key& key, int weight){
        int index ;
        if(keyIndex.Exist(key, index)){
            int currentReal = heap.OrginalWeight(index) ;
            int newReal = currentReal + weight ;
            heap.UpdateWeight(index, newReal + Offset) ;
        }
        else{
            heap.push(key, weight + Offset) ;
        }
        LazyDeletion() ;
    }
    bool getTop(Key& outKey){
        LazyDeletion() ;
        if(heap.isEmpty()){
            return false ;
        }
        outKey = heap.top().key ;
        return true ;
    }
    Key getTopOrThrow(){
        Key key ;
        if(getTop(key)){
            return key ;
        }
        else{
            throw runtime_error("FadingMap is empty") ;
        }
    }
    void Tick(){
        Offset++ ;
        LazyDeletion() ;
    }
    int getSize(){
        return (heap.getSize()) ;
    }
    bool isEmpty(){
        return (heap.isEmpty()) ;
    }
    int RealWeight(const Key& key){
        int index ;
        if(keyIndex.Exist(key, index) == false){
            return 0 ;
        }
        return (heap.OrginalWeight(index)) ;
    }
} ;
int main(){
    FadingMap<string> first ;
    first.Insert("Apple", 5) ;
    first.Insert("Banana", 3) ;
    string top ;
    assert(first.getTop(top) && top == "Apple") ;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 1);
    cout << "Test 1 : Basic Inset Pass ✔" << '\n' ;
    first.Insert("Banana", 10) ;
    assert(first.getTop(top) && top == "Banana") ;
    SetConsoleTextAttribute(h, 2);
    cout << "Test 2 : Update Pass ✔" << '\n' ;
    for(int i = 0 ; i < 5 ; i++){
        first.Tick() ;
    }
    assert(first.RealWeight("Apple") == 0) ;
    SetConsoleTextAttribute(h, 3);
    cout << "Test 3 : Tick Decays and Purges Pass ✔" << '\n' ;
    assert(first.getTop(top) && top == "Banana") ;
    SetConsoleTextAttribute(h, 4);
    cout << "Test 4 : Top Survives after purge Pass ✔" << '\n' ;
    for(int i = 0 ; i < 8 ; i++){
        first.Tick() ;
    } 
    assert(first.isEmpty()) ;
    SetConsoleTextAttribute(h, 5);
    cout << "Test 5 : Map become Empty Pass ✔" << '\n' ;
    first.Insert("Cherry", 100) ;
    assert(first.getTop(top) && top == "Cherry") ;
    SetConsoleTextAttribute(h, 6);
    cout << "Test 6 : Insert after Empty Pass ✔" << '\n' ;
    FadingMap<int> second ;
    second.Insert(1, 10);
    second.Insert(2, 50);
    second.Insert(3, 30);
    int Top ;
    assert(second.getTop(Top) && Top == 2) ;
    second.Insert(3, 25) ;
    assert(second.getTop(Top) && Top == 3) ;
    SetConsoleTextAttribute(h, 7);
    cout << "Test 7 : MultiKey heap Pass ✔" << '\n' ;
    return 0 ;
}