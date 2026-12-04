// Use once after operator>> when the next record starts on the next line.
void discard_line_remainder(istream &in = cin) {
    in.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Read exactly one line. Return false if getline fails. A blank line is an empty record.
// Read the integer prefix using formatted extraction. O(line length)
// time and space for the line and parsed values.
bool read_integer_line(vector<int>& numbers, istream &in = cin) {
    string line;
    if (!getline(in, line)) return false;
    istringstream ss(line);
    int num;
    numbers.clear();
    while (ss >> num) numbers.push_back(num);
    return true;
}
