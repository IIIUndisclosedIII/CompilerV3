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


	class SourceLocation
	{
		std::uint32_t m_line;
		std::uint32_t m_column;
		std::uint32_t m_offset;

	public:

		std::uint32_t GetLine() const
		{
			return m_line;
		}

		std::uint32_t GetColumn() const
		{
			return m_column;
		}

		std::uint32_t GetOffset() const
		{
			return m_offset;
		}

		static SourceLocation Zero()
		{
			return {};
		}
		SourceLocation WithChars(std::uint32_t columnoffset) const
		{
			auto copy = *this;
			copy.m_column += columnoffset;
			copy.m_offset += columnoffset;
			return copy;
		}
		SourceLocation WithLinuxNewLine() const
		{
			auto copy = *this;
			copy.m_column = 0;
			copy.m_line++;
			copy.m_offset++;
			return copy;
		}
		SourceLocation WithWindowsNewLine() const
		{
			auto copy = *this;
			copy.m_column = 0;
			copy.m_line++;
			copy.m_offset++;
			copy.m_offset++;
			return copy;
		}

	};
	class SourceRange
	{
	public:
		SourceLocation m_start;
		SourceLocation m_end;

		static SourceRange FromLocation(const SourceLocation& l)
		{
			return SourceRange{.m_start = l};
		}
		static SourceRange FromSimpleRange(int f, int t)
		{
			return SourceRange{ .m_start = xtd::SourceLocation::Zero().WithChars(f),.m_end = xtd::SourceLocation::Zero().WithChars(t)};
		}

		SourceRange WithLength(std::uint32_t l) const
		{
			auto c = *this;
			c.m_end = c.m_start;
			c.m_end = c.m_end.WithChars(l);
			return c;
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



