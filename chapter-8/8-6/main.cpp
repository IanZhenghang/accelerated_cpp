// in the first call,  copy takes each key-value pair from m, and use back_inserter to append 
// it to x using push_back, and each pair has the type stdpair<const int, const string>,
// so x must accept push_back and the type,it may be a vector or list of the type.

// in the second call, copy m is the destination, back_inserter will try to call m.push_back()
// but map don't support push_back, so the call fails to compiles