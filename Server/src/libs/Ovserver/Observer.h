#pragma once
#include <list>
#include <functional>

template <class T>
class Observer
{
public:
	Observer(std::function<void(T value)> function)
		:function(function) {}

	~Observer() = default;

	void OnNext(T value)
	{
		function(value);
	}

private:
	std::function<void(T value)> function;
};

