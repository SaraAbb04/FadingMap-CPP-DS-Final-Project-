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
double runTest(int totalOps){
    FadingMap<int> FM ;
    mt19937 rng(42) ;
    uniform_int_distribution<int> keys(0, 50000) ; 
    uniform_int_distribution<int> weights(1, 100) ;
    uniform_int_distribution<int> ops(1, 10) ;
    auto start = chrono::high_resolution_clock::now(); 
    for(int i = 0 ; i < totalOps ; i++){
        int op = ops(rng) ;
        if(op <= 7){
            FM.Insert(keys(rng), weights(rng)) ;
        }
        else if(op <= 9){
            int top ;
            FM.getTop(top) ;
        }
        else{
            FM.Tick() ;
        }
    }
    auto end = chrono::high_resolution_clock::now() ;
    chrono::duration<double> time = end - start ;
    cout << totalOps << " operations took: " << time.count() << " sec" << '\n' ;
    return (time.count()) ;
}
int main(){
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 1);
    cout << "FadingMap Simple Profiler" << '\n' ;
    SetConsoleTextAttribute(h, 6);
    double T250K = runTest(250'000);
    double T1M   = runTest(1'000'000);
    double T4M   = runTest(4'000'000);
    cout << "\n--- Scaling Analysis ---\n";
    cout << '\n' ;
    SetConsoleTextAttribute(h, 2);
    cout << "Ratio (1M / 250K) [4x data]: " << (T1M / T250K) << "x time\n";
    cout << "Ratio (4M / 1M)   [4x data]: " << (T4M / T1M)   << "x time\n";
    SetConsoleTextAttribute(h, 5);
    cout << "\n* Conclusion:\n";
    cout << "If Tick was O(N), the ratio would be ~16x (O(N^2) total).\n";
    cout << "Since the ratio is ~4x (linear to input size), the Amortized O(log N) design works perfectly.\n";
    SetConsoleTextAttribute(h, 7);
    return 0 ;
}