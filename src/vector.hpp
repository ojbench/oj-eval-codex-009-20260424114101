#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"

#include <climits>
#include <cstddef>

namespace sjtu
{
/**
 * a data container like std::vector
 * store data in a successive memory and support random access.
 */
template<typename T>
class vector
{
public:
	/**
	 * TODO
	 * a type for actions of the elements of a vector, and you should write
	 *   a class named const_iterator with same interfaces.
	 */
	/**
	 * you can see RandomAccessIterator at CppReference for help.
	 */
	class const_iterator;
	class iterator
	{
	// The following code is written for the C++ type_traits library.
	// Type traits is a C++ feature for describing certain properties of a type.
	// For instance, for an iterator, iterator::value_type is the type that the
	// iterator points to.
	// STL algorithms and containers may use these type_traits (e.g. the following
	// typedef) to work properly. In particular, without the following code,
	// @code{std::sort(iter, iter1);} would not compile.
	// See these websites for more information:
	// https://en.cppreference.com/w/cpp/header/type_traits
	// About value_type: https://blog.csdn.net/u014299153/article/details/72419713
	// About iterator_category: https://en.cppreference.com/w/cpp/iterator
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = T;
		using pointer = T*;
		using reference = T&;
		using iterator_category = std::output_iterator_tag;

	private:
		const vector<T> *owner = nullptr;
		size_t index = 0;
		iterator(const vector<T> *o, size_t i) : owner(o), index(i) {}
		friend class vector<T>;
	public:
		/**
		 * return a new iterator which pointer n-next elements
		 * as well as operator-
		 */
		iterator operator+(const int &n) const { return iterator(owner, index + static_cast<size_t>(n)); }
		iterator operator-(const int &n) const { return iterator(owner, index - static_cast<size_t>(n)); }
		// return the distance between two iterators,
		// if these two iterators point to different vectors, throw invaild_iterator.
            int operator-(const iterator &rhs) const
            {
                if (owner != rhs.owner) throw invalid_iterator();
                long long diff = static_cast<long long>(index) - static_cast<long long>(rhs.index);
                return static_cast<int>(diff);
            }
            iterator& operator+=(const int &n) { index = static_cast<size_t>(static_cast<long long>(index) + static_cast<long long>(n)); return *this; }
            iterator& operator-=(const int &n) { index = static_cast<size_t>(static_cast<long long>(index) - static_cast<long long>(n)); return *this; }
		/**
		 * TODO iter++
		 */
		iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }
		/**
		 * TODO ++iter
		 */
		iterator& operator++() { ++index; return *this; }
		/**
		 * TODO iter--
		 */
		iterator operator--(int) { iterator tmp = *this; --(*this); return tmp; }
		/**
		 * TODO --iter
		 */
		iterator& operator--() { --index; return *this; }
		/**
		 * TODO *it
		 */
		T& operator*() const { return const_cast<T&>(owner->at(index)); }
		/**
		 * a operator to check whether two iterators are same (pointing to the same memory address).
		 */
		bool operator==(const iterator &rhs) const { return owner == rhs.owner && index == rhs.index; }
		bool operator==(const const_iterator &rhs) const;
		/**
		 * some other operator for iterator.
		 */
		bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
		bool operator!=(const const_iterator &rhs) const;
	};
	/**
	 * TODO
	 * has same function as iterator, just for a const object.
	 */
	class const_iterator
	{
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = T;
		using pointer = T*;
		using reference = T&;
		using iterator_category = std::output_iterator_tag;

	private:
		const vector<T> *owner = nullptr;
		size_t index = 0;
		const_iterator(const vector<T> *o, size_t i) : owner(o), index(i) {}
		friend class vector<T>;
		friend class iterator;
	public:
		const_iterator() = default;
		const T &operator*() const { return owner->at(index); }
		const_iterator operator+(const int &n) const { return const_iterator(owner, index + static_cast<size_t>(n)); }
		const_iterator operator-(const int &n) const { return const_iterator(owner, index - static_cast<size_t>(n)); }
		int operator-(const const_iterator &rhs) const {
			if (owner != rhs.owner) throw invalid_iterator();
			long long diff = static_cast<long long>(index) - static_cast<long long>(rhs.index);
			if (diff > INT_MAX) return INT_MAX;
			if (diff < INT_MIN) return INT_MIN;
			return static_cast<int>(diff);
		}
		const_iterator& operator+=(const int &n) { index += static_cast<size_t>(n); return *this; }
		const_iterator& operator-=(const int &n) { index -= static_cast<size_t>(n); return *this; }
		const_iterator operator++(int) { const_iterator tmp = *this; ++(*this); return tmp; }
		const_iterator& operator++() { ++index; return *this; }
		const_iterator operator--(int) { const_iterator tmp = *this; --(*this); return tmp; }
		const_iterator& operator--() { --index; return *this; }
		bool operator==(const const_iterator &rhs) const { return owner == rhs.owner && index == rhs.index; }
		bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
		bool operator==(const iterator &rhs) const { return owner == rhs.owner && index == rhs.index; }
		bool operator!=(const iterator &rhs) const { return !(*this == rhs); }

	};
	/**
	 * TODO Constructs
	 * At least two: default constructor, copy constructor
	 */
	vector() : _data(nullptr), _size(0), _cap(0) {}
	vector(const vector &other) : _data(nullptr), _size(0), _cap(0) {
		if (other._size == 0) return;
		_cap = other._size;
		_data = static_cast<T*>(::operator new(_cap * sizeof(T)));
		try {
			for (size_t i = 0; i < other._size; ++i) new (_data + i) T(other._data[i]);
			_size = other._size;
		} catch (...) {
			for (size_t i = 0; i < _size; ++i) _data[i].~T();
			::operator delete(_data);
			_data = nullptr; _cap = _size = 0;
			throw;
		}
	}
	/**
	 * TODO Destructor
	 */
	~vector() { clear_storage(); }
	/**
	 * TODO Assignment operator
	 */
	vector &operator=(const vector &other) {
		if (this == &other) return *this;
		// Strong exception safety via copy-then-swap style without std::swap
		vector tmp(other);
		swap_with(tmp);
		return *this;
	}
	/**
	 * assigns specified element with bounds checking
	 * throw index_out_of_bound if pos is not in [0, size)
	 */
	T & at(const size_t &pos) {
		if (pos >= _size) throw index_out_of_bound();
		return _data[pos];
	}
	const T & at(const size_t &pos) const {
		if (pos >= _size) throw index_out_of_bound();
		return _data[pos];
	}
	/**
	 * assigns specified element with bounds checking
	 * throw index_out_of_bound if pos is not in [0, size)
	 * !!! Pay attentions
	 *   In STL this operator does not check the boundary but I want you to do.
	 */
	T & operator[](const size_t &pos) {
		if (pos >= _size) throw index_out_of_bound();
		return _data[pos];
	}
	const T & operator[](const size_t &pos) const {
		if (pos >= _size) throw index_out_of_bound();
		return _data[pos];
	}
	/**
	 * access the first element.
	 * throw container_is_empty if size == 0
	 */
	const T & front() const { if (_size == 0) throw container_is_empty(); return _data[0]; }
	/**
	 * access the last element.
	 * throw container_is_empty if size == 0
	 */
	const T & back() const { if (_size == 0) throw container_is_empty(); return _data[_size - 1]; }
	/**
	 * returns an iterator to the beginning.
	 */
	iterator begin() { return iterator(this, 0); }
	const_iterator begin() const { return const_iterator(this, 0); }
	const_iterator cbegin() const { return const_iterator(this, 0); }
	/**
	 * returns an iterator to the end.
	 */
	iterator end() { return iterator(this, _size); }
	const_iterator end() const { return const_iterator(this, _size); }
	const_iterator cend() const { return const_iterator(this, _size); }
	/**
	 * checks whether the container is empty
	 */
	bool empty() const { return _size == 0; }
	/**
	 * returns the number of elements
	 */
	size_t size() const { return _size; }
	/**
	 * clears the contents
	 */
	void clear() {
		for (size_t i = 0; i < _size; ++i) {
			_data[i].~T();
		}
		_size = 0;
	}
	/**
	 * inserts value before pos
	 * returns an iterator pointing to the inserted value.
	 */
	iterator insert(iterator pos, const T &value) {
		if (pos.owner != this || pos.index > _size) throw invalid_iterator();
		size_t ind = pos.index;
		ensure_capacity_for_insert();
		if (_cap > _size) {
			// shift in place
			for (size_t i = _size; i > ind; --i) {
				new (_data + i) T(_data[i - 1]);
				_data[i - 1].~T();
			}
			new (_data + ind) T(value);
			++_size;
			return iterator(this, ind);
		}
		// Should not reach here because ensure_capacity_for_insert will grow when needed
		return iterator(this, ind);
	}
	/**
	 * inserts value at index ind.
	 * after inserting, this->at(ind) == value
	 * returns an iterator pointing to the inserted value.
	 * throw index_out_of_bound if ind > size (in this situation ind can be size because after inserting the size will increase 1.)
	 */
	iterator insert(const size_t &ind, const T &value) {
		if (ind > _size) throw index_out_of_bound();
		return insert(iterator(this, ind), value);
	}
	/**
	 * removes the element at pos.
	 * return an iterator pointing to the following element.
	 * If the iterator pos refers the last element, the end() iterator is returned.
	 */
	iterator erase(iterator pos) {
		if (pos.owner != this || pos.index >= _size) throw invalid_iterator();
		size_t ind = pos.index;
		// Destroy element at ind, then shift left by assignment
		_data[ind].~T();
		for (size_t i = ind; i + 1 < _size; ++i) {
			new (_data + i) T(_data[i + 1]);
			_data[i + 1].~T();
		}
		--_size;
		return iterator(this, ind > _size ? _size : ind);
	}
	/**
	 * removes the element with index ind.
	 * return an iterator pointing to the following element.
	 * throw index_out_of_bound if ind >= size
	 */
	iterator erase(const size_t &ind) {
		if (ind >= _size) throw index_out_of_bound();
		return erase(iterator(this, ind));
	}
	/**
	 * adds an element to the end.
	 */
	void push_back(const T &value) {
		if (_size == _cap) grow_capacity();
		new (_data + _size) T(value);
		++_size;
	}
	/**
	 * remove the last element from the end.
	 * throw container_is_empty if size() == 0
	 */
	void pop_back() {
		if (_size == 0) throw container_is_empty();
		--_size;
		_data[_size].~T();
	}
	private:
		T *_data;
		size_t _size;
		size_t _cap;
		void clear_storage() {
			if (_data) {
				for (size_t i = 0; i < _size; ++i) _data[i].~T();
				::operator delete(_data);
			}
			_data = nullptr; _size = 0; _cap = 0;
		}
		void swap_with(vector &other) {
			T *td = _data; _data = other._data; other._data = td;
			size_t ts = _size; _size = other._size; other._size = ts;
			size_t tc = _cap; _cap = other._cap; other._cap = tc;
		}
		void grow_capacity() {
			size_t newCap = _cap ? (_cap << 1) : 1;
			T *newData = static_cast<T*>(::operator new(newCap * sizeof(T)));
			// move/copy construct elements into new storage
			for (size_t i = 0; i < _size; ++i) {
				new (newData + i) T(_data[i]);
			}
			// destroy old
			for (size_t i = 0; i < _size; ++i) _data[i].~T();
			::operator delete(_data);
			_data = newData; _cap = newCap;
		}
		void ensure_capacity_for_insert() {
			if (_size == _cap) grow_capacity();
		}
	};

	inline bool vector<T>::iterator::operator==(const typename vector<T>::const_iterator &rhs) const { return owner == rhs.owner && index == rhs.index; }
	inline bool vector<T>::iterator::operator!=(const typename vector<T>::const_iterator &rhs) const { return !(*this == rhs); }


}

#endif
