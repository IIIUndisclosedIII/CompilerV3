#pragma once
#include <cstdint>
#include <source_location>
#include <vector>
#include <string>
#include <map>
#include "classes.h"
#include <format>
#include <filesystem>
#include "tools.h"

namespace msgs
{
	class UnspecifiedError
	{
	public:
		std::wstring ToString() const
		{
			return L"Unspecified error";
		}
	};
	class SkippedToken
	{
		wchar_t m_token;
		SkippedToken(wchar_t w)
			: m_token(w)
		{

		}
	public:
		static SkippedToken WithToken(wchar_t w)
		{
			return SkippedToken(w);
		}
		
		std::wstring ToString() const
		{
			return std::format(L"Skipped unknown token: {}", m_token);
		}
	};
	class MissingClosingTag
	{
		wchar_t m_token;
		MissingClosingTag(wchar_t w)
			: m_token(w)
		{

		}
	public:
		static MissingClosingTag WithToken(wchar_t w)
		{
			return MissingClosingTag(w);
		}
		
		std::wstring ToString() const
		{
			return std::format(L"Missing Closing Tag : {}", m_token);
		}
	};

}

class Msg : public xtd::OneOf<msgs::UnspecifiedError, msgs::SkippedToken, msgs::MissingClosingTag>
{
public:
	using xtd::OneOf<msgs::UnspecifiedError, msgs::SkippedToken, msgs::MissingClosingTag>::OneOf;
	std::wstring ToString() const
	{
		return Invoke([](const auto& msg) -> std::wstring
			{
				return msg.ToString();
			});
	}
};

enum class Severity
{
	unspecified,
};

class Color
{
public:
	int m_value;
};

inline constexpr Color COL_Punctuation{ 0 };
inline constexpr Color COL_RuntimeName{ 1 };
inline constexpr Color COL_CompileTimeOperator{ 2 };
inline constexpr Color COL_RuntimeOperator{ 3 };
inline constexpr Color COL_CompileTimeName{ 4 };
inline constexpr Color COL_Comment{ 5 };
inline constexpr Color COL_Numeric{ 6 };
inline constexpr Color COL_BACKERROR{ 0 };



class Info
{
	Msg m_msg;
	Severity m_severity = Severity::unspecified;
public:

	static Info Empty()
	{
		return {};
	}

	Info WithMsg(Msg m)
	{ 
		auto c = *this;
		c.m_msg = m;
		return c;
	}

	Info WithSeverity(Severity s)
	{
		auto c = *this;
		c.m_severity = s;
		return c;
	}

	std::wstring ToString() const
	{
		return m_msg.ToString();
	}

};
class Lowlight
{
	xtd::SourceRange m_range;
	Color m_color;

public:
	int GetFrom() const
	{
		return m_range.m_start.GetOffset();
	}
	auto GetColor() const
	{
		return m_color;
	}
	int GetTo() const
	{
		return m_range.m_end.GetOffset();
	}

	static Lowlight Empty()
	{
		return Lowlight();
	}

	Lowlight WithLocation(xtd::SourceRange range) const
	{
		auto c = *this;
		c.m_range = range;
		return c;
	}

	Lowlight WithColor(Color color) const
	{
		auto c = *this;
		c.m_color = color;
		return c;
	}

	auto GetRange() const
	{
		return m_range;
	}



};

class Highlight
{
	xtd::SourceRange m_range;
	Color m_color;
	Msg m_hint;

public:
	static Highlight Empty()
	{
		return Highlight{};
	}

	auto GetFrom() const
	{
		return m_range.m_start.GetOffset();
	}
	auto GetTo() const
	{
		return m_range.m_end.GetOffset();
	}
	auto GetColor() const
	{
		return m_color;
	}

	auto GetRange() const
	{
		return m_range;
	}

	Highlight WithLocation(const xtd::SourceRange& range) const 
	{
		auto c = *this;
		c.m_range = range;
		return c;
	}
	Highlight WithHint(Msg hint) const 
	{
		auto c = *this;
		c.m_hint = hint;
		return c;
	}
	Highlight WithColor(Color color) const 
	{
		auto c = *this;
		c.m_color = color;
		return c;
	}

};
class Out
{
private:

	std::vector<std::tuple<std::source_location,Info>> m_logs;
	std::vector<Highlight> m_highlights;
	std::vector<Lowlight> m_lowlights;

public:

	static Out& GetStandardOut()
	{
		static Out out;
		return out;
	}
	
	static Out& GetTrashBin()
	{
		static Out out;
		out.Clear();
		return out;
	}
	
	void Print(const Info& msg, std::source_location s = std::source_location::current())
	{
		m_logs.push_back(std::tuple(s, msg));
	}
	
	void AddHighlight(Highlight l)
	{		
		Merge(m_highlights, l);
	}
	void AddLowlight(Lowlight l)
	{
		Merge(m_lowlights, l);
	}

	std::wstring AsOutputLine(const std::source_location& l)
	{
		const std::string_view fn(l.function_name());
		return std::format(L"{} {} {} :", std::filesystem::path(l.file_name()).wstring(),std::wstring(fn.begin(), fn.end()),l.line());
	}
	std::wstring AsOutputLog()
	{
		std::wstring r;
		for (const auto& [s, info] : m_logs)
		{
			r += AsOutputLine(s) + info.ToString() + L"\r\n";
		}
		return r;
	}

	void Merge(std::vector<Highlight>& highlights, Highlight incoming)
	{
		if (incoming.GetFrom() >= incoming.GetTo())
			return;

		std::vector<Highlight> result;
		result.reserve(highlights.size() + 2);

		for (const auto& existing : highlights)
		{
			// No intersection.
			if (existing.GetTo() <= incoming.GetFrom() or existing.GetFrom()  >= incoming.GetTo())
			{
				result.push_back(existing);
				continue;
			}

			// Preserve the part before the incoming range.
			if (existing.GetFrom() < incoming.GetFrom())
			{		
				result.push_back(existing.WithLocation(existing.GetRange().WithLength(incoming.GetFrom() - existing.GetFrom())));
			}

			// Preserve the part after the incoming range.
			if (existing.GetTo() > incoming.GetTo())
			{
				result.push_back(existing.WithLocation(xtd::SourceRange::FromSimpleRange(incoming.GetTo(),existing.GetTo())));
			}
		}

		result.push_back(std::move(incoming));
		std::ranges::sort(result, {}, &Highlight::GetFrom);

		highlights = std::move(result);
	}
	void Merge(std::vector<Lowlight>& highlights, Lowlight incoming)
	{
		if (incoming.GetFrom() >= incoming.GetTo())
			return;

		std::vector<Lowlight> result;
		result.reserve(highlights.size() + 2);

		for (const auto& existing : highlights)
		{
			// No intersection.
			if (existing.GetTo() <= incoming.GetFrom() or existing.GetFrom()  >= incoming.GetTo())
			{
				result.push_back(existing);
				continue;
			}

			// Preserve the part before the incoming range.
			if (existing.GetFrom() < incoming.GetFrom())
			{		
				result.push_back(existing.WithLocation(existing.GetRange().WithLength(incoming.GetFrom() - existing.GetFrom())));
			}

			// Preserve the part after the incoming range.
			if (existing.GetTo() > incoming.GetTo())
			{
				result.push_back(existing.WithLocation(xtd::SourceRange::FromSimpleRange(incoming.GetTo(),existing.GetTo())));
			}
		}

		result.push_back(std::move(incoming));
		std::ranges::sort(result, {}, &Lowlight::GetFrom);

		highlights = std::move(result);
	}

	
	std::wstring AsJsonObject(const Highlight& r)
	{
		return std::format(LR"({{"from":{},"to":{},"color":{}}})",r.GetFrom(),r.GetTo(),r.GetColor().m_value);
	}
	std::wstring AsJsonObject(const Lowlight& r)
	{
		return std::format(LR"({{"from":{},"to":{},"color":{}}})",r.GetFrom(),r.GetTo(),r.GetColor().m_value);
	}

	std::wstring GetHiglightsAsJson()
	{
		std::wstring result = L"[";

		bool first = true;

		for (const auto& h : m_highlights)
		{
			if (not first)
				result += L",";

			result += AsJsonObject(h);
			first = false;
		}

		result += L"]";

		return result;
	}
	std::wstring GetLowlightsAsJson()
	{
		std::wstring result = L"[";

		bool first = true;

		for (const auto& h : m_lowlights)
		{
			if (not first)
				result += L",";

			result += AsJsonObject(h);
			first = false;
		}

		result += L"]";

		return result;
	}

	void Clear()
	{
		m_logs.clear();
		m_highlights.clear();
		m_lowlights.clear();
	}
};
