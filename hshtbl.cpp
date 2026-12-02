#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cassert>

/*		
 * 0	-
 * 1	-
 * 2	-
 * 3	5
 * 4	9
 * 5
 * 6
 * 7
 *
 */

// index = hash(key) % size
// i want to put 60 in ht -> 60 % 8 (is size) = 4

struct Entry {
	std::string key;
	int value;
	bool isOccupied = false;
	bool isNotTombstone = true;
};

class Hashtable {
	private:
		std::vector<Entry> m_table;
		int m_size;     // track the number of stored elements
		int m_capacity; // fixed size of Hashtable

		int hashFunc(const std::string& key) const { return std::hash<std::string>{}(key) % m_capacity; }
		
	public:										
		Hashtable(int initCapacity) : m_capacity(initCapacity), m_size(0), m_table(initCapacity) {}

		void insert(const std::string& key, int value) {
			if (m_size >= m_capacity) {
				return;
			}
			
			int start = hashFunc(key);
			int index = start;
			int step = 1;

			int firstTombstone = -1;

			while ((m_table[index].isOccupied || !m_table[index].isNotTombstone) && step <= m_capacity) {
				if (m_table[index].isOccupied && m_table[index].key == key) {
					m_table[index].value = value;
					return;
				}
				if (!m_table[index].isNotTombstone && firstTombstone == -1) {
					firstTombstone = index;
				}
				index = (start + step * step) % m_capacity;
				step++;
			}

			int target = (firstTombstone != -1) ? firstTombstone : index;
			m_table[target].key = key;
			m_table[target].value = value;
			m_table[target].isOccupied = true;
			m_table[target].isNotTombstone = true;
			m_size++;

		}

		void delete_(const std::string& key) {
			int start = hashFunc(key);
			int index = start;
			int step = 1;

			while ((m_table[index].isOccupied || !m_table[index].isNotTombstone) && step <= m_capacity) {
				if (m_table[index].isOccupied && m_table[index].key == key) {
					m_table[index].key.clear();
					m_table[index].value = -999999;
					m_table[index].isNotTombstone = false;
					m_table[index].isOccupied = false; 
					m_size--;
					return;
				}
				index = (start + step * step) % m_capacity;
				step++;
			}
		}

		// tombstone implementation
		/* */

		int search(const std::string& key) const {
			int start = hashFunc(key);
			int index = start;
			int step = 1;

			while ((m_table[index].isOccupied || !m_table[index].isNotTombstone) && step <= m_capacity) {
				if (m_table[index].isOccupied && m_table[index].key == key) {
					return m_table[index].value;
				}
				index = (start + step * step) % m_capacity;
				step++;
			}

			return -1;
		}

		void print() const {
			for (int i = 0; i < m_capacity; ++i) {
				std::cout << i << ": ";
				if (m_table[i].isOccupied) {
					std::cout << m_table[i].key << " -> " << m_table[i].value << "\n";
				} else if (!m_table[i].isNotTombstone) {
					std::cout << "[tombstone]\n";
				} else {
					std::cout << "[empty]\n";
				}
			}
			std::cout << "---\n";
		}

};

int main() {

	Hashtable ht(8);

	ht.insert("muadh", 19);
	ht.insert("khan", 25);
	ht.insert("hello", 20494);
	ht.print();

	assert(ht.search("muadh") == 19);
	assert(ht.search("khan") == 25);
	assert(ht.search("hello") == 20494);
	assert(ht.search("nonexist") == -1);

	ht.insert("muadh", 99);
	assert(ht.search("muadh") == 99);
	ht.print();

	ht.delete_("muadh");
	assert(ht.search("muadh") == -1);
	assert(ht.search("khan") == 25);
	assert(ht.search("hello") == 20494);
	ht.print();

	ht.delete_("nonexist");
	assert(ht.search("hello") == 20494);

	ht.insert("new_key", 777);
	assert(ht.search("new_key") == 777);
	assert(ht.search("hello") == 20494);
	ht.print();

	ht.insert("k4", 4);
	ht.insert("k5", 5);
	ht.insert("k6", 6);
	ht.insert("k7", 7);
	ht.insert("k8", 8);
	ht.insert("overflow", 999);
	assert(ht.search("overflow") == -1);
	ht.print();

	return 0;
}