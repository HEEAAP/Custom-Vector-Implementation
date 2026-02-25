#ifndef CUSTOM_VECTOR_H
#define CUSTOM_VECTOR_H

#include <cstddef>
#include <memory>
#include <utility>
#include <new>

template<typename T>
class Vector {
	private:
		T* data_ = nullptr;
		std::size_t size_{ 0 };
		std::size_t capacity_{ 0 };

	public:
		Vector() noexcept = default; //Default constructor.

		//Copy constructor
		Vector(const Vector& other) {
			data_ = static_cast<T*>(::operator new(other.capacity_ * sizeof(T)));
			capacity_ = other.capacity_;
			size_ = other.size_;

			for (std::size_t i{ 0 }; i < size_; ++i)
				std::construct_at(&data_[i], other.data_[i]);
		}

		//Move constructor
		Vector(Vector&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_){
			other.data_ = nullptr;
			other.size_ = { 0 };
			other.capacity_ = { 0 };
		}

		~Vector() {
			//Destroy the actual objects
			for (std::size_t i{ 0 }; i < size_; ++i)
				std::destroy_at(&data_[i]);

			//Free up the block of memory we used
			::operator delete(data_);
		}

		void reserve(std::size_t newCap) {
			if (newCap <= capacity_) return;

			//Allocate raw memory
			T* newData = static_cast<T*>(::operator new(newCap * sizeof(T)));

			//Transfer elements from old memory to new memory
			for (std::size_t i{ 0 }; i < size_; ++i)
				std::construct_at(&newData[i], std::move(data_[i]));

			//Clean up - destroy old objects and free old memory
			for (std::size_t i{ 0 }; i < size_; ++i) 
				std::destroy_at(&data_[i]);

			::operator delete(data_);

			//Update pointers
			data_ = newData;
			capacity_ = newCap;
		}

		void pushBack(T&& value) {
			if (size_ == capacity_)
				reserve(capacity_ == 0 ? 1 : capacity_ * 2);
			std::construct_at(&data_[size_], std::move(value));
			++size_;
		}

		template<typename... Args>
		void emplaceBack(Args&&... args) {
			if (size_ == capacity_)
				reserve(capacity_ == 0 ? 1 : capacity_ * 2);
			std::construct_at(&data_[size_], std::forward<Args>(args)...);
			++size_;
		}

		void pop() {
			if (size_ > 0) {
				--size_; //Move the boundary
				std::destroy_at(&data_[size_]); //Destroy the object at the old boundary
			}
		}

		void clear() noexcept {
			for (std::size_t i{ 0 }; i < size_; ++i)
				std::destroy_at(&data_[i]);
			size_ = 0;
		}

		//Nonconst version of operator overloading
		auto operator[](std::size_t index) -> T& {
			return data_[index];
		}

		//Const version
		auto operator[](std::size_t index) const -> const T& {
			return data_[index];
		}

		//Copy and move assignment
		auto operator=(Vector other) noexcept -> Vector& {
			std::swap(data_, other.data_);
			std::swap(size_, other.size_);
			std::swap(capacity_, other.capacity_);
			return *this;
		}

		//needed for the range based for loops
		auto begin() noexcept -> T* { return data_; }
		auto end() noexcept -> T* { return data_ + size_; }

		auto begin() const noexcept -> const T* { return data_; }
		auto end() const noexcept -> const T* { return data_ + size_; }

		//Getters
		size_t size() const {
			return size_;
		}

		bool empty() const {
			return size_ == 0 ? true : false;
		}
};

#endif