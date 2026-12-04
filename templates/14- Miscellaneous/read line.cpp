// Use once after operator>> when the next record starts on the next line.
void discard_line_remainder(istream &in = cin) {
    in.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Read exactly one line. EOF -> nullopt, blank line -> empty vector.
// Read the integer prefix using formatted extraction. O(line length)
// time and space for the line and parsed values.
optional<vector<int>> read_integer_line(istream &in = cin) {
    string line;
    if (!getline(in, line)) return nullopt;
    istringstream ss(line);
    int num;
    vector<int> numbers;
    while (ss >> num) numbers.push_back(num);
    return numbers;
}
