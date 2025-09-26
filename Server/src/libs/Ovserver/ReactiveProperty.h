#pragma once
#include "Observable.h"

template<class T>
class ReactiveProperty : public Observable<T>
{
public:
	/// <summary>
	/// 引数なしコンストラクタ
	/// </summary>
	ReactiveProperty() = default;

	/// <summary>
	/// 引数ありコンストラクタ
	/// </summary>
	/// <param name="value"></param>
	ReactiveProperty(T value)
		:value(value)
	{}

	/// <summary>
	/// デストラクタ
	/// </summary>
	~ReactiveProperty() = default;

	/// <summary>
	/// ゲッター
	/// </summary>
	/// <returns></returns>
	T GetValue() const
	{
		return value;
	}

	/// <summary>
	/// セッター
	/// </summary>
	/// <param name="value"></param>
	/// <returns></returns>
	void SetValue(T value)
	{
		this->value = value;
	}

	//オペレーターオーバーロード
	T& operator +(const T& value)
	{
		if (this->value != (this->value + value))
		{
			this->value += value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	T& operator ++()
	{
		++this->value;
		this->OnNext(value);
		return this->value;
	}

	T& operator +=(const T& value)
	{
		if (this->value != (this->value + value))
		{
			this->value += value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	T& operator -(const T& value)
	{
		if (this->value != (this->value - value))
		{
			this->value -= value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	T& operator --()
	{
		--this->value;
		this->OnNext(this->value);
		return this->value;
	}

	T& operator -=(const T& value)
	{
		if (this->value != (this->value - value))
		{
			this->value -= value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	T& operator *(const T& value)
	{
		if (this->value != (this->value * value))
		{
			this->value *= value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	T& operator *=(const T& value)
	{
		if (this->value != (this->value * value))
		{
			this->value *= value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	T& operator /(const T& value)
	{
		if (this->value != (this->value / value))
		{
			this->value /= value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	T& operator /=(const T& value)
	{
		if (this->value != (this->value / value))
		{
			this->value /= value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	T& operator =(const T& value)
	{
		if (this->value != value)
		{
			this->value = value;
			this->OnNext(this->value);
		}
		return this->value;
	}

	bool operator ==(const T& value)
	{
		if (this->value != value)
		{
			return false;
		}
		return true;
	}

private:
	T value;
};