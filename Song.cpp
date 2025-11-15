#include <iostream>
#include <string.h>
#include "Song.h"
using namespace std;
int Song::next_id_ = 1;
namespace
{
    string trim_copy(const string &s)
    {
        size_t start = 0;
        size_t end = s.size();

        while (start < end && isspace(static_cast<unsigned char>(s[start])))
            ++start;
        while (end > start && isspace(static_cast<unsigned char>(s[end - 1])))
            --end;

        return s.substr(start, end - start);
    }
    string to_lower_copy(const string &s) 
    {
        string copy;
        for (unsigned char c : s)
        {
            copy += tolower(c);
        }
        return copy;
    }
    string join_tags(const vector<string> &tags) 
    {
        if (tags.empty())
            return "";
        string conString(tags[0]);
        vector<string> slice(tags.begin() + 1, tags.end());
        for (string tag : slice)
        {
            conString += ", " + tag;
        }
        return conString;
    }
}

Song::Song(const std::string &title,
           const std::string &artist,
           int duration_sec,
           int rating)
{
    string titleCopy(trim_copy(title));
    string artistCopy(trim_copy(artist));
    if (titleCopy.empty())
    {
        cout << "[错误] 标题不能为空\n";
        return;
    }
    if (artistCopy.empty())
    {
        cout << "[错误] 艺人不能为空\n";
        return;
    }
    if (duration_sec <= 0)
    {
        cout << "[错误] 时长必须为正整数（秒）\n";
        return;
    }
    if (rating < 1 || rating > 5)
    {
        cout << "[错误] 评分必须在 1...5 之间\n";
        return;
    }
    id_ = next_id_++;
    title_ = titleCopy;
    artist_ = artistCopy;
    duration_sec_ = duration_sec;
    rating_ = rating;
    valid_ = true;
}

bool Song::set_title(const std::string &t)
{
    string tCopy(trim_copy(t));
    if (tCopy.empty())
    {
        cout << "[提示] 标题不能为空，已忽略本次修改\n";
        return false;
    }
    else
    {
        title_ = tCopy;
        return true;
    }
}

bool Song::set_artist(const std::string &a)
{
    string aCopy(trim_copy(a));
    if (aCopy.empty())
    {
        cout << "[提示] 艺人不能为空，已忽略本次修改\n";
        return false;
    }
    else
    {
        artist_ = aCopy;
        return true;
    }
}

bool Song::set_duration(int sec)
{
    if (sec <= 0)
    {
        cout << "[提示] 时长需为正整数，已忽略本次修改\n";
        return false;
    }
    else
    {
        duration_sec_ = sec;
        return true;
    }
}
bool Song::set_rating(int r)
{
    if (r < 1 || r > 5)
    {
        cout << "[提示] 评分需在 1..5，已忽略本次修改\n";
        return false;
    }
    else
    {
        rating_ = r;
        return true;
    }
}
bool Song::add_tag(const std::string &tag)
{
    string tagCopy(trim_copy(tag));
    if (tagCopy.empty())
    {
        cout << "[提示] 空标签已忽略\n";
        return false;
    }
    for (string current_tag : tags_)
    {
        if (to_lower_copy(current_tag) == to_lower_copy(tagCopy))
        {
            cout << "[提示] 标签已存在（忽略大小写）\n";
            return false;
        }
    }
    tags_.push_back(tagCopy);
    return true;
}
bool Song::remove_tag(const std::string &tag)
{
    string tagCopy(trim_copy(tag));
    tagCopy = to_lower_copy(tagCopy);
    for (int i = 0; i <= tags_.size() - 1; i++)
    {
        if (tagCopy == to_lower_copy(tags_[i]))
        {
            tags_.erase((tags_.begin() + i));
            return true;
        }
    }
    cout << "[提示] 未找到该标签\n";
    return false;
}
bool Song::matches_keyword(const std::string &kw) const
{
    string kwCopy(trim_copy(kw));
    kwCopy = to_lower_copy(kwCopy);
    if (kwCopy.empty())
    {
        return false;
    }
    string titleCopy(to_lower_copy(title_));
    string artistCopy(to_lower_copy(artist_));
    if (titleCopy.find(kwCopy) != string::npos)
        return true;
    if (artistCopy.find(kwCopy) != string::npos)
        return true;
    for (string tag : tags_)
    {
        string tagCopy(to_lower_copy(tag));
        if (tagCopy.find(kwCopy) != string::npos)
            return true;
    }
    return false;
}
std::ostream &operator<<(std::ostream &os, const Song &s)
{
    string tagString;
    if (s.tags_.empty())
        tagString = "";
    else
        tagString = "  [tags: " + join_tags(s.tags_) + "]";
    os << "[#" << s.id_ << "] " << s.artist_ << " - " << s.title_ << " (" << s.duration_sec_ << "s) " << string(s.rating_, '*') << tagString;
    return os;
}
bool operator<(const Song &a, const Song &b)
{
    if (a.rating_ > b.rating_)
        return true;
    else if (a.rating_ == b.rating_)
    {
        if (a.title_ < b.title_)
            return true;
        else if (a.title_ == b.title_)
        {
            return a.id_ < b.id_;
        }
        else
            return false;
    }
    else
        return false;
}