// Send one query line and flush before reading a signed integer response.
// Empty result means EOF or an invalid response. Interpret judge sentinels
// according to the problem before issuing another query.
optional<int> try_ask(const string &s){
    cout<<"? "<<s<<endl;
    int ret;
    if (!(cin>>ret)) return nullopt;
    return ret;
}

// Compatibility wrapper for protocols where a response is mandatory.
int ask(string s){
    auto ret = try_ask(s);
    if (!ret) throw runtime_error("interactive response missing or invalid");
    return *ret;
}

// Emit ! x y, or ! -1 for protocols using that impossibility answer.
void ans(int x,int y){
  cout<<"! ";
  if(x == -1) cout<<x;
  else cout<<x<<" "<<y;
  cout<<endl;
}
