// ASCII lowercase letters a..z only. O(n + 26) time, O(26) auxiliary space.
string count_sort(const string &s) {
    size_t cnt[26]{};
    for (unsigned char c : s) {
        assert(c >= 'a' && c <= 'z');
        cnt[c-'a']++;
    }
    string sorted;
    sorted.reserve(s.size());
    for (int i = 0; i < 26; ++i) sorted.append(cnt[i], char(i+'a'));
    return sorted;
}
