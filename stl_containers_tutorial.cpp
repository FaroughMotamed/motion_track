/*
C++20 STL CONTAINERS: TABLES AND RUNNABLE EXAMPLES
================================================

Build (no OpenCV or other third-party libraries required):
    g++ -std=c++20 -Wall -Wextra -Wpedantic stl_containers_tutorial.cpp -o stl_tutorial
Run on Linux:
    ./stl_tutorial

All examples use explicit types: no placeholder type deduction.
The examples are single-threaded. They demonstrate containers, not a complete
thread-safe video recorder. Assertions check example results; keep assertions
active while learning (do not build this tutorial with -DNDEBUG).

READING ORDER
1. Read the reference tables below.
2. Read demo_vector(), demo_deque(), and demo_queue() first.
3. Study maps/sets and then demo_pre_record_and_batch_transfer().
4. Run the file and change the examples to experiment.

DECLARATION SYNTAX
    std::vector<int> numbers{10, 20};
    std::       = standard-library namespace
    vector      = container template
    <int>       = stored element type
    numbers     = object name
    {10, 20}    = initial element values

    std::map<std::string, int> counts;
    First template argument = key type; second = mapped value type.
    std::array<int, 3> dimensions{};
    Second template argument = element count, known at compile time.

REFERENCE TABLE: MAIN METHODS, LISTED VERTICALLY
Methods are representative, not exhaustive. All names below are in std::.
Each container occupies several rows so each method is on its own line.
"--" means no additional entry in that column, not an unavailable operation.
splice()/splice_after() transfer nodes, rather than create new values.

Container                    | Access / lookup         | Add / transfer          | Remove                 
----------------------------------------------------------------------------------------------------------
array<T, N>                  | []                      | Assign existing items   | Cannot change size     
                             | at()                    | fill()                  | --                     
                             | front()                 | --                      | --                     
                             | back()                  | --                      | --                     
                             | data()                  | --                      | --                     
Use: Fixed-size contiguous sequence

vector<T>                    | []                      | push_back()             | pop_back()             
                             | at()                    | emplace_back()          | erase()                
                             | front()                 | insert()                | clear()                
                             | back()                  | emplace()               | --                     
                             | data()                  | --                      | --                     
Use: Default resizable sequence; contiguous storage

deque<T>                     | []                      | push_front()            | pop_front()            
                             | at()                    | push_back()             | pop_back()             
                             | front()                 | emplace_front()         | erase()                
                             | back()                  | emplace_back()          | clear()                
                             | --                      | insert()                | --                     
                             | --                      | emplace()               | --                     
Use: Frequent changes at both ends; frame history

list<T>                      | front()                 | push_front()            | pop_front()            
                             | back()                  | push_back()             | pop_back()             
                             | Iterators               | emplace_front()         | erase()                
                             | --                      | emplace_back()          | remove()               
                             | --                      | insert()                | clear()                
                             | --                      | emplace()               | --                     
                             | --                      | splice()                | --                     
Use: Known-position edits; transfer linked nodes

forward_list<T>              | front()                 | push_front()            | pop_front()            
                             | Forward iterators       | emplace_front()         | erase_after()          
                             | --                      | insert_after()          | remove()               
                             | --                      | emplace_after()         | clear()                
                             | --                      | splice_after()          | --                     
Use: Singly linked list; forward traversal

map<K, V>                    | find()                  | insert()                | erase()                
                             | contains()              | emplace()               | clear()                
                             | at()                    | try_emplace()           | --                     
                             | []                      | insert_or_assign()      | --                     
                             | lower_bound()           | --                      | --                     
                             | upper_bound()           | --                      | --                     
                             | equal_range()           | --                      | --                     
                             | count()                 | --                      | --                     
Use: Unique keys; iteration sorted by key

multimap<K, V>               | find()                  | insert()                | erase()                
                             | contains()              | emplace()               | clear()                
                             | count()                 | --                      | --                     
                             | equal_range()           | --                      | --                     
                             | lower_bound()           | --                      | --                     
                             | upper_bound()           | --                      | --                     
Use: Sorted keys with duplicates allowed

unordered_map<K, V>          | find()                  | insert()                | erase()                
                             | contains()              | emplace()               | clear()                
                             | at()                    | try_emplace()           | --                     
                             | []                      | insert_or_assign()      | --                     
                             | count()                 | --                      | --                     
                             | equal_range()           | --                      | --                     
Use: Unique keys; average constant-time lookup

unordered_multimap<K, V>     | find()                  | insert()                | erase()                
                             | contains()              | emplace()               | clear()                
                             | count()                 | --                      | --                     
                             | equal_range()           | --                      | --                     
Use: Hash lookup with duplicate keys

set<T>                       | find()                  | insert()                | erase()                
                             | contains()              | emplace()               | clear()                
                             | count()                 | --                      | --                     
                             | equal_range()           | --                      | --                     
                             | lower_bound()           | --                      | --                     
                             | upper_bound()           | --                      | --                     
Use: Unique sorted values

multiset<T>                  | find()                  | insert()                | erase()                
                             | contains()              | emplace()               | clear()                
                             | count()                 | --                      | --                     
                             | equal_range()           | --                      | --                     
                             | lower_bound()           | --                      | --                     
                             | upper_bound()           | --                      | --                     
Use: Sorted values with duplicates allowed

unordered_set<T>             | find()                  | insert()                | erase()                
                             | contains()              | emplace()               | clear()                
                             | count()                 | --                      | --                     
                             | equal_range()           | --                      | --                     
Use: Unique values; average constant-time membership

unordered_multiset<T>        | find()                  | insert()                | erase()                
                             | contains()              | emplace()               | clear()                
                             | count()                 | --                      | --                     
                             | equal_range()           | --                      | --                     
Use: Hash membership with duplicate values

queue<T>                     | front()                 | push()                  | pop() removes front    
                             | back()                  | emplace()               | --                     
Use: FIFO: recording work

stack<T>                     | top()                   | push()                  | pop() removes top      
                             | --                      | emplace()               | --                     
Use: LIFO: undo/history traversal

priority_queue<T>            | top()                   | push()                  | pop() removes top      
                             | --                      | emplace()               | --                     
Use: Priority order; largest first by default


COMMON OPERATIONS TABLE
Operation                 | Supported containers
--------------------------|-------------------------------------------------
empty()                   | All containers/adapters listed above
size()                    | All listed above except forward_list
begin(), end()            | Ordinary containers; not queue/stack/priority_queue
Range-based for           | Ordinary containers; not the three adapters
reserve()                 | vector and all four unordered containers
capacity()                | vector
resize()                  | vector, deque, list, forward_list
clear()                   | Resizable ordinary containers; not the adapters
sort() member             | list, forward_list
std::sort(begin, end)     | vector, deque, array (sortable element types)
swap()                    | All listed; obey allocator/type requirements

TERMS AND RULES
- Sequence containers store elements in a sequence: array/vector/deque/lists.
- Ordered associative containers use sorted keys: map/set and their multi forms.
- Unordered associative containers use hashing; iteration order is unspecified.
- queue/stack/priority_queue are adapters with intentionally restricted APIs.
- vector is contiguous; deque is not guaranteed contiguous.
- vector append is amortized O(1); removing its front shifts remaining elements.
- deque supports efficient push/pop at both ends.
- list insertion/erasure is O(1) at a known iterator; finding it can be O(n).
- Ordered map/set lookups are O(log n); hash lookups average O(1), worst O(n).
- priority_queue top is O(1); push/pop are O(log n), ignoring allocation costs.
- pop()/pop_front()/pop_back() remove elements and return nothing.
- Check empty() before front()/back()/top()/pop operations.
- [] on a sequence does not check bounds; at() checks and may throw.
- map/unordered_map [] inserts a default mapped value when a key is missing.
- set elements and map keys cannot be changed in place through iterators.
- Mutations may invalidate iterators/references; rules vary by container.
- reserve() changes capacity, not size. resize() changes size.
- Neither queue nor deque is automatically bounded or synchronized.
- emplace constructs from arguments; it does not always outperform push.
- const T& reads an existing element without making a value copy.
- T& allows modification of that existing element.
- std::move permits move operations; it does not itself perform a transfer.
- For cv::Mat, copies normally share pixels. clone() copies the pixels.
- A production recorder needs ownership rules, a mutex/condition variable,
  bounded total queued frames/bytes, event boundaries, and drain-on-close.
*/

#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <deque>
#include <forward_list>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// Print any container supporting iteration. This is a function template:
// Container is supplied by the compiler from the argument's actual type.
template <typename Container>
void print_sequence(const std::string& label, const Container& values)
{
    std::cout << label << ": ";
    for (const typename Container::value_type& value : values)
    {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

void demo_vector()
{
    std::cout << "\n1. VECTOR\n";
    std::vector<int> values{10, 20, 30};
    values.reserve(20); // At least 20 slots; still only 3 elements.
    assert(values.size() == 3);
    values.push_back(40);
    values.emplace_back(50);
    values.insert(values.begin() + 1, 15);
    assert(values.at(1) == 15);
    values[0] = 5; // Unchecked indexed access.
    values.pop_back();
    values.erase(values.begin()); // Shifts subsequent elements.

    for (int& value : values)
    {
        value *= 2;
    }
    print_sequence("Modified vector", values);
    values.resize(6, 0); // Add zero-valued elements to reach size 6.
    assert(values.size() == 6);
    values.clear();
    assert(values.empty()); // clear does not normally release capacity.
}

void demo_array()
{
    std::cout << "\n2. ARRAY\n";
    std::array<int, 3> dimensions{640, 480, 3};
    dimensions.at(0) = 1280;
    assert(dimensions.size() == 3);
    print_sequence("Dimensions", dimensions);
    dimensions.fill(0); // Assign all existing elements; size stays 3.
    assert(dimensions.front() == 0);
}

void demo_deque()
{
    std::cout << "\n3. DEQUE\n";
    std::deque<int> values{20, 30};
    values.push_front(10);
    values.emplace_back(40);
    assert(values.front() == 10 && values.back() == 40);
    values.pop_front();
    values.pop_back();
    assert(values[0] == 20);
    print_sequence("Remaining deque", values);
}

void demo_linked_lists()
{
    std::cout << "\n4. LIST AND FORWARD_LIST\n";
    std::list<int> values{10, 30};
    std::list<int>::iterator position = values.begin();
    ++position; // Now points at 30.
    values.insert(position, 20);
    values.erase(position); // Erased iterator must not be reused.
    values.push_front(5);
    values.remove(10); // Remove all elements equal to 10.

    std::list<int> extra{40, 50};
    values.splice(values.end(), extra); // Transfer all extra nodes.
    assert(extra.empty());
    values.sort(); // list uses its own member sort.
    print_sequence("List", values);

    std::forward_list<int> forward{20, 30};
    forward.push_front(10);
    forward.insert_after(forward.before_begin(), 5);
    forward.erase_after(forward.before_begin()); // Remove 5.
    forward.remove(20);
    forward.sort();
    print_sequence("Forward list", forward);
    // forward_list has neither size() nor back().
}

void demo_queue()
{
    std::cout << "\n5. QUEUE: FIRST IN, FIRST OUT\n";
    std::queue<std::string> pending;
    pending.push("frame 1");
    pending.emplace("frame 2");
    assert(pending.front() == "frame 1");
    while (!pending.empty())
    {
        // Obtain the item before pop; pop returns nothing.
        std::string next = std::move(pending.front());
        pending.pop();
        std::cout << "Save " << next << '\n';
    }
}

void demo_stack_and_priority_queue()
{
    std::cout << "\n6. STACK AND PRIORITY_QUEUE\n";
    std::stack<std::string> undo;
    undo.push("first action");
    undo.push("second action");
    assert(undo.top() == "second action");
    undo.pop();
    std::cout << "Remaining action: " << undo.top() << '\n';

    std::priority_queue<int> priorities;
    priorities.push(2);
    priorities.push(10);
    priorities.push(5);
    assert(priorities.top() == 10); // Largest value is first by default.
    while (!priorities.empty())
    {
        std::cout << priorities.top() << ' ';
        priorities.pop();
    }
    std::cout << '\n';

    // A greater comparator makes the smallest element the top.
    std::priority_queue<int, std::vector<int>, std::greater<int>> smallest_first;
    smallest_first.push(8);
    smallest_first.push(3);
    assert(smallest_first.top() == 3);
}

void demo_map()
{
    std::cout << "\n7. MAP\n";
    std::map<std::string, int> camera_ids;
    camera_ids.emplace("laptop", 0);
    camera_ids.try_emplace("external", 2);
    camera_ids.insert_or_assign("external", 4);
    assert(camera_ids.at("external") == 4);

    if (camera_ids.contains("laptop"))
    {
        std::cout << "Laptop ID: " << camera_ids.at("laptop") << '\n';
    }

    // find() returns end() when no matching key exists; no insertion occurs.
    std::map<std::string, int>::const_iterator found = camera_ids.find("missing");
    assert(found == camera_ids.end());
    assert(camera_ids.size() == 2);

    const int default_id = camera_ids["missing"]; // Inserts value-initialized int: 0.
    assert(default_id == 0 && camera_ids.size() == 3);
    camera_ids.erase("missing");

    for (const std::pair<const std::string, int>& entry : camera_ids)
    {
        std::cout << entry.first << " -> " << entry.second << '\n';
    }
}

void demo_multimap()
{
    std::cout << "\n8. MULTIMAP\n";
    std::multimap<std::string, int> events;
    events.emplace("motion", 101);
    events.emplace("motion", 102);
    events.emplace("lost", 103);
    assert(events.count("motion") == 2);

    // equal_range returns [first, second): all entries matching this key.
    using iterator_type = std::multimap<std::string, int>::const_iterator;
    const std::pair<iterator_type, iterator_type> range = events.equal_range("motion");
    for (iterator_type position = range.first; position != range.second; ++position)
    {
        std::cout << "Motion event: " << position->second << '\n';
    }
    events.erase("motion"); // Key-based erase removes all matching entries.
    assert(events.count("motion") == 0);
}

void demo_unordered_maps()
{
    std::cout << "\n9. UNORDERED MAPS\n";
    std::unordered_map<std::string, int> counters;
    counters.reserve(8); // Prepares hash-table capacity, not elements.
    counters.try_emplace("captured", 100);
    counters.insert_or_assign("recorded", 90);
    ++counters["recorded"];
    assert(counters.contains("recorded") && counters.at("recorded") == 91);
    for (const std::pair<const std::string, int>& entry : counters)
    {
        std::cout << entry.first << ": " << entry.second << '\n';
    } // Output order is unspecified.

    std::unordered_multimap<std::string, int> events;
    events.emplace("motion", 1);
    events.emplace("motion", 2);
    assert(events.count("motion") == 2);
    events.erase("motion");
    assert(events.empty());
}

void demo_sets()
{
    std::cout << "\n10. SET FAMILIES\n";
    std::set<int> unique_ids{2, 0, 2};
    unique_ids.insert(4);
    unique_ids.emplace(6);
    assert(unique_ids.size() == 4 && unique_ids.contains(2));
    unique_ids.erase(0);
    print_sequence("Sorted unique IDs", unique_ids);

    std::multiset<int> repeated_ids{2, 2, 4};
    assert(repeated_ids.count(2) == 2);
    // Iterator erase removes just one occurrence.
    std::multiset<int>::iterator found = repeated_ids.find(2);
    if (found != repeated_ids.end())
    {
        repeated_ids.erase(found);
    }
    assert(repeated_ids.count(2) == 1);

    std::unordered_set<int> seen_ids{1, 3, 3};
    assert(seen_ids.size() == 2);
    seen_ids.insert(5);
    assert(seen_ids.contains(5));

    std::unordered_multiset<int> repeated_hash_ids{7, 7, 9};
    assert(repeated_hash_ids.count(7) == 2);
    repeated_hash_ids.erase(7); // Remove all matching values.
    assert(!repeated_hash_ids.contains(7));
}

void demo_algorithms()
{
    std::cout << "\n11. ALGORITHMS AND ITERATORS\n";
    std::vector<int> values{30, 10, 20};
    std::sort(values.begin(), values.end());
    assert(values.front() == 10);

    std::vector<int>::iterator found = std::find(values.begin(), values.end(), 20);
    if (found != values.end())
    {
        *found = 25; // Dereference an iterator to access its element.
    }
    print_sequence("Sorted, then edited", values);

    // C++20 convenience: remove matching values without manual iterator handling.
    std::erase(values, 25);
    assert(values.size() == 2);
}

// A tiny frame stand-in keeps this tutorial independent of OpenCV.
// In motion_track, use your real Frame with its annotated image and timestamp.
struct demo_frame
{
    int frame_id{0};
    std::chrono::steady_clock::time_point received_at{};
};

void demo_pre_record_and_batch_transfer()
{
    std::cout << "\n12. PRE-RECORD HISTORY AND BATCH TRANSFER\n";
    using frame_batch = std::deque<demo_frame>;
    frame_batch history;
    std::queue<frame_batch> pending_batches;
    const std::chrono::milliseconds history_duration{2000};
    const std::size_t max_history_frames{100};
    const std::chrono::steady_clock::time_point start{};

    // Simulate one new annotated frame per second, from t=0 through t=4.
    for (int index{0}; index < 5; ++index)
    {
        history.push_back(demo_frame{index, start + std::chrono::seconds{index}});
        // Remove ALL frames older than the permitted time window.
        while (!history.empty() &&
               history.back().received_at - history.front().received_at > history_duration)
        {
            history.pop_front();
        }
        // An additional count bound prevents unbounded memory at high input FPS.
        while (history.size() > max_history_frames)
        {
            history.pop_front();
        }
    }
    assert(history.size() == 3); // t=2, t=3, t=4; boundaries are inclusive.
    assert(history.front().frame_id == 2);

    // Motion starts: transfer the pre-record deque as one batch.
    frame_batch pre_motion_batch;
    pre_motion_batch.swap(history); // Constant-time with these standard allocators.
    assert(history.empty());
    pending_batches.push(std::move(pre_motion_batch));

    // Later motion/post-motion frames follow the history in FIFO order.
    frame_batch live_batch;
    live_batch.push_back(demo_frame{5, start + std::chrono::seconds{5}});
    pending_batches.push(std::move(live_batch));

    // A real worker would move a batch out under the queue mutex, release the
    // mutex, and only then encode it. This demonstration is single-threaded.
    std::vector<int> saved_ids;
    while (!pending_batches.empty())
    {
        frame_batch batch = std::move(pending_batches.front());
        pending_batches.pop();
        for (const demo_frame& frame : batch)
        {
            saved_ids.push_back(frame.frame_id);
            std::cout << "Save annotated frame " << frame.frame_id << '\n';
        }
    }
    assert((saved_ids == std::vector<int>{2, 3, 4, 5}));
    // Production queue capacity must count total frames/bytes, NOT just batches.
    // No separate post-motion buffer is needed: keep submitting during its timer.
}

int main()
{
    demo_vector();
    demo_array();
    demo_deque();
    demo_linked_lists();
    demo_queue();
    demo_stack_and_priority_queue();
    demo_map();
    demo_multimap();
    demo_unordered_maps();
    demo_sets();
    demo_algorithms();
    demo_pre_record_and_batch_transfer();
    std::cout << "\nAll tutorial checks passed.\n";
    return 0;
}
