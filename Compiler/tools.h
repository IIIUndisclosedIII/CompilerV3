#pragma once
#include <stack>
#include <span>
#include <vector>

namespace xtd
{
	template<typename TT>
	class onDelete
	{
	public:
		onDelete(TT&& fn)
			: m_fn(std::move(fn))
		{

		}

		onDelete(const onDelete<TT>& fn) = delete;
		onDelete& operator=(const onDelete<TT>& o) = delete;

		TT m_fn;

		~onDelete<TT>()
		{
			m_fn();
		}
	};

	template<class T>
	struct ConsumableSpan
	{
	private:
		std::stack<std::span<const T>> m_savepoints;
		std::span<const T> m_span;

	public:

		ConsumableSpan(std::span<const T> s) : m_span(s) {}

		auto CreateSavePoint()
		{
			m_savepoints.push(m_span);
			return onDelete([span = m_span, &savepoints = m_savepoints]
				{
					if (savepoints.top().data() == span.data())
					{
						savepoints.pop();
					}
				});
		};

		void RestoreLastSavePoint()
		{
			m_span = m_savepoints.top();
		}

		void DeleteLastSavePoint()
		{
			m_savepoints.pop();
		}

		bool IsEmpty() const
		{
			return m_span.empty();
		}

		const T& Peek()
		{
			return m_span.front();
		}

		T Consume()
		{
			auto& s = m_span[0];
			m_span = m_span.subspan(1);
			return s;
		}

		

	};



	class StringExt
	{
	public:
		static std::wstring Concat(std::wstring a, std::wstring b, std::wstring c)
		{
			return a + b + c;
		}

		static std::wstring Interleave(std::span<const std::wstring> w, std::wstring i)
		{
			std::wstring r;
			for (const auto& d : std::views::take(w,w.size()-1))
			{
				r += d;
				r += i;
			}

			r += w.back();
		}

	};
}



