/**
 * implement a container like std::linked_hashmap
 */
#ifndef SJTU_LINKEDHASHMAP_HPP
#define SJTU_LINKEDHASHMAP_HPP

// only for std::equal_to<T> and std::hash<T>
#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {
    /**
     * In linked_hashmap, iteration ordering is differ from map,
     * which is the order in which keys were inserted into the map.
     * You should maintain a doubly-linked list running through all
     * of its entries to keep the correct iteration order.
     *
     * Note that insertion order is not affected if a key is re-inserted
     * into the map.
     */
    
template<
	class Key,
	class T,
	class Hash = std::hash<Key>,
	class Equal = std::equal_to<Key>
> class linked_hashmap {
public:
	/**
	 * the internal type of data.
	 * it should have a default constructor, a copy constructor.
	 * You can use sjtu::linked_hashmap as value_type by typedef.
	 */
	typedef pair<const Key, T> value_type;

private:
	// Internal node structure
	struct Node {
		value_type data;
		Node* prev;
		Node* next;
		Node* bucket_next;
		
		Node(const value_type& val, Node* p = nullptr, Node* n = nullptr, Node* bn = nullptr)
			: data(val), prev(p), next(n), bucket_next(bn) {}
	};

	// Hash table structure
	static const size_t INITIAL_CAPACITY = 16;
	static const double LOAD_FACTOR;
	
	size_t capacity;
	size_t element_count;
	Node** buckets;
	
	// Doubly linked list for insertion order
	Node* head;
	Node* tail;

	// Hash function
	size_t getBucketIndex(const Key& key) const {
		Hash hash_func;
		return hash_func(key) % capacity;
	}

	// Helper functions
	void rehash() {
		size_t new_capacity = capacity * 2;
		Node** new_buckets = new Node*[new_capacity]();
		
		for (size_t i = 0; i < capacity; i++) {
			Node* current = buckets[i];
			while (current) {
				Node* next = current->bucket_next;
				size_t new_index = Hash()(current->data.first) % new_capacity;
				
				// Insert at front of new bucket
				current->bucket_next = new_buckets[new_index];
				new_buckets[new_index] = current;
				
				current = next;
			}
		}
		
		delete[] buckets;
		buckets = new_buckets;
		capacity = new_capacity;
	}

public:

	/**
	 * see BidirectionalIterator at CppReference for help.
	 *
	 * if there is anything wrong throw invalid_iterator.
	 *     like it = linked_hashmap.begin(); --it;
	 *       or it = linked_hashmap.end(); ++end();
	 */
	class const_iterator;
	class iterator {
	private:
		Node* node;
		const linked_hashmap* container;
		
	public:
		// The following code is written for the C++ type_traits library.
		// Type traits is a C++ feature for describing certain properties of a type.
		// For instance, for an iterator, iterator::value_type is the type that the
		// iterator points to.
		// STL algorithms and containers may use these type_traits (e.g. the following
		// typedef) to work properly.
		// See these websites for more information:
		// https://en.cppreference.com/w/cpp/header/type_traits
		// About value_type: https://blog.csdn.net/u014299153/article/details/72419713
		// About iterator_category: https://en.cppreference.com/w/cpp/iterator
		using difference_type = std::ptrdiff_t;
		using value_type = typename linked_hashmap::value_type;
		using pointer = value_type*;
		using reference = value_type&;
		using iterator_category = std::output_iterator_tag;


		iterator() : node(nullptr), container(nullptr) {}
		iterator(Node* n, const linked_hashmap* c) : node(n), container(c) {}
		iterator(const iterator &other) : node(other.node), container(other.container) {}
		
		/**
		 * TODO iter++
		 */
		iterator operator++(int) {
			iterator temp = *this;
			if (node) {
				node = node->next;
			} else {
				throw invalid_iterator();
			}
			return temp;
		}
		/**
		 * TODO ++iter
		 */
		iterator & operator++() {
			if (node) {
				node = node->next;
			} else {
				throw invalid_iterator();
			}
			return *this;
		}
		/**
		 * TODO iter--
		 */
		iterator operator--(int) {
			iterator temp = *this;
			if (node) {
				node = node->prev;
			} else if (container && container->tail) {
				node = container->tail;
			} else {
				throw invalid_iterator();
			}
			return temp;
		}
		/**
		 * TODO --iter
		 */
		iterator & operator--() {
			if (node) {
				node = node->prev;
			} else if (container && container->tail) {
				node = container->tail;
			} else {
				throw invalid_iterator();
			}
			return *this;
		}
		/**
		 * a operator to check whether two iterators are same (pointing to the same memory).
		 */
		value_type & operator*() const {
			if (!node) throw invalid_iterator();
			return node->data;
		}
		bool operator==(const iterator &rhs) const {
			return node == rhs.node;
		}
		bool operator==(const const_iterator &rhs) const {
			return node == rhs.node;
		}
		/**
		 * some other operator for iterator.
		 */
		bool operator!=(const iterator &rhs) const {
			return node != rhs.node;
		}
		bool operator!=(const const_iterator &rhs) const {
			return node != rhs.node;
		}

		/**
		 * for the support of it->first.
		 * See <http://kelvinh.github.io/blog/2013/11/20/overloading-of-member-access-operator-dash-greater-than-symbol-in-cpp/> for help.
		 */
		value_type* operator->() const noexcept {
			if (!node) return nullptr;
			return &(node->data);
		}
		
		friend class linked_hashmap;
		friend class const_iterator;
	};
 
	class const_iterator {
		// it should has similar member method as iterator.
		//  and it should be able to construct from an iterator.
		private:
			const Node* node;
			const linked_hashmap* container;
			
		public:
			using difference_type = std::ptrdiff_t;
			using value_type = typename linked_hashmap::value_type;
			using pointer = const value_type*;
			using reference = const value_type&;
			using iterator_category = std::output_iterator_tag;
			
			const_iterator() : node(nullptr), container(nullptr) {}
			const_iterator(const Node* n, const linked_hashmap* c) : node(n), container(c) {}
			const_iterator(const const_iterator &other) : node(other.node), container(other.container) {}
			const_iterator(const iterator &other) : node(other.node), container(other.container) {}
			
			// Similar methods as iterator
			const_iterator operator++(int) {
				const_iterator temp = *this;
				if (node) {
					node = node->next;
				} else {
					throw invalid_iterator();
				}
				return temp;
			}
			
			const_iterator& operator++() {
				if (node) {
					node = node->next;
				} else {
					throw invalid_iterator();
				}
				return *this;
			}
			
			const_iterator operator--(int) {
				const_iterator temp = *this;
				if (node) {
					node = node->prev;
				} else if (container && container->tail) {
					node = container->tail;
				} else {
					throw invalid_iterator();
				}
				return temp;
			}
			
			const_iterator& operator--() {
				if (node) {
					node = node->prev;
				} else if (container && container->tail) {
					node = container->tail;
				} else {
					throw invalid_iterator();
				}
				return *this;
			}
			
			const value_type& operator*() const {
				if (!node) throw invalid_iterator();
				return node->data;
			}
			
			const value_type* operator->() const noexcept {
				if (!node) return nullptr;
				return &(node->data);
			}
			
			bool operator==(const const_iterator &rhs) const {
				return node == rhs.node;
			}
			
			bool operator==(const iterator &rhs) const {
				return node == rhs.node;
			}
			
			bool operator!=(const const_iterator &rhs) const {
				return node != rhs.node;
			}
			
			bool operator!=(const iterator &rhs) const {
				return node != rhs.node;
			}
			
			friend class linked_hashmap;
	};
 
	/**
	 * TODO two constructors
	 */
	linked_hashmap() : capacity(INITIAL_CAPACITY), element_count(0), head(nullptr), tail(nullptr) {
		buckets = new Node*[capacity]();
	}
	
	linked_hashmap(const linked_hashmap &other) : capacity(other.capacity), element_count(0), head(nullptr), tail(nullptr) {
		buckets = new Node*[capacity]();
		try {
			const Node* current = other.head;
			while (current) {
				insert(current->data);
				current = current->next;
			}
		} catch (...) {
			clear();
			delete[] buckets;
			throw;
		}
	}

	/**
	 * TODO assignment operator
	 */
	linked_hashmap & operator=(const linked_hashmap &other) {
		if (this == &other) return *this;
		
		// Clear current content
		clear();
		delete[] buckets;
		
		// Allocate new buckets
		capacity = other.capacity;
		buckets = new Node*[capacity]();
		
		// Copy elements
		const Node* current = other.head;
		while (current) {
			insert(current->data);
			current = current->next;
		}
		
		return *this;
	}

	/**
	 * TODO Destructors
	 */
	~linked_hashmap() {
		clear();
		delete[] buckets;
	}
 
	/**
	 * TODO
	 * access specified element with bounds checking
	 * Returns a reference to the mapped value of the element with key equivalent to key.
	 * If no such element exists, an exception of type `index_out_of_bound'
	 */
	T & at(const Key &key) {
		iterator it = find(key);
		if (it == end()) {
			throw index_out_of_bound();
		}
		return it->second;
	}
	
	const T & at(const Key &key) const {
		const_iterator it = find(key);
		if (it == cend()) {
			throw index_out_of_bound();
		}
		return it->second;
	}

	/**
	 * TODO
	 * access specified element
	 * Returns a reference to the value that is mapped to a key equivalent to key,
	 *   performing an insertion if such key does not already exist.
	 */
	T & operator[](const Key &key) {
		pair<iterator, bool> result = insert(value_type(key, T()));
		return result.first->second;
	}

	/**
	 * behave like at() throw index_out_of_bound if such key does not exist.
	 */
	const T & operator[](const Key &key) const {
		return at(key);
	}
 
	/**
	 * return a iterator to the beginning
	 */
	iterator begin() {
		return iterator(head, this);
	}
	
	const_iterator cbegin() const {
		return const_iterator(head, this);
	}

	/**
	 * return a iterator to the end
	 * in fact, it returns past-the-end.
	 */
	iterator end() {
		return iterator(nullptr, this);
	}
	
	const_iterator cend() const {
		return const_iterator(nullptr, this);
	}

	/**
	 * checks whether the container is empty
	 * return true if empty, otherwise false.
	 */
	bool empty() const {
		return element_count == 0;
	}

	/**
	 * returns the number of elements.
	 */
	size_t size() const {
		return element_count;
	}

	/**
	 * clears the contents
	 */
	void clear() {
		Node* current = head;
		while (current) {
			Node* next = current->next;
			delete current;
			current = next;
		}
		head = tail = nullptr;
		element_count = 0;
		
		// Clear buckets but keep the array
		for (size_t i = 0; i < capacity; i++) {
			buckets[i] = nullptr;
		}
	}
 
	/**
	 * insert an element.
	 * return a pair, the first of the pair is
	 *   the iterator to the new element (or the element that prevented the insertion),
	 *   the second one is true if insert successfully, or false.
	 */
	pair<iterator, bool> insert(const value_type &value) {
		// Check if key already exists
		iterator existing = find(value.first);
		if (existing != end()) {
			return pair<iterator, bool>(existing, false);
		}
		
		// Check if rehash is needed
		if (element_count + 1 > capacity * LOAD_FACTOR) {
			rehash();
		}
		
		// Create new node
		Node* newNode = new Node(value);
		
		// Add to linked list (at the end to maintain insertion order)
		if (!head) {
			head = tail = newNode;
		} else {
			newNode->prev = tail;
			tail->next = newNode;
			tail = newNode;
		}
		
		// Add to hash table bucket
		size_t index = getBucketIndex(value.first);
		newNode->bucket_next = buckets[index];
		buckets[index] = newNode;
		
		element_count++;
		return pair<iterator, bool>(iterator(newNode, this), true);
	}
 
	/**
	 * erase the element at pos.
	 *
	 * throw if pos pointed to a bad element (pos == this->end() || pos points an element out of this)
	 */
	void erase(iterator pos) {
		if (pos == end() || pos.container != this) {
			throw invalid_iterator();
		}
		
		Node* node = pos.node;
		if (!node) return;
		
		// Remove from linked list
		if (node->prev) {
			node->prev->next = node->next;
		} else {
			head = node->next;
		}
		
		if (node->next) {
			node->next->prev = node->prev;
		} else {
			tail = node->prev;
		}
		
		// Remove from hash table bucket
		size_t index = getBucketIndex(node->data.first);
		Node* current = buckets[index];
		Node* prev = nullptr;
		
		while (current) {
			if (current == node) {
				if (prev) {
					prev->bucket_next = current->bucket_next;
				} else {
					buckets[index] = current->bucket_next;
				}
				break;
			}
			prev = current;
			current = current->bucket_next;
		}
		
		delete node;
		element_count--;
	}
 
	/**
	 * Returns the number of elements with key
	 *   that compares equivalent to the specified argument,
	 *   which is either 1 or 0
	 *     since this container does not allow duplicates.
	 */
	size_t count(const Key &key) const {
		return find(key) != cend() ? 1 : 0;
	}

	/**
	 * Finds an element with key equivalent to key.
	 * key value of the element to search for.
	 * Iterator to an element with key equivalent to key.
	 *   If no such element is found, past-the-end (see end()) iterator is returned.
	 */
	iterator find(const Key &key) {
		size_t index = getBucketIndex(key);
		Node* current = buckets[index];
		Equal eq;
		
		while (current) {
			if (eq(current->data.first, key)) {
				return iterator(current, this);
			}
			current = current->bucket_next;
		}
		return end();
	}
	
	const_iterator find(const Key &key) const {
		size_t index = getBucketIndex(key);
		Node* current = buckets[index];
		Equal eq;
		
		while (current) {
			if (eq(current->data.first, key)) {
				return const_iterator(current, this);
			}
			current = current->bucket_next;
		}
		return cend();
	}
};

// Static member initialization
template<class Key, class T, class Hash, class Equal>
const double linked_hashmap<Key, T, Hash, Equal>::LOAD_FACTOR = 0.75;

}

#endif
