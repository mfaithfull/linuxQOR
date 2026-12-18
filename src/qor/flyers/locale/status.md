Status: First pass
The exported surface is the part of std::locale a non-copyable
flyer handle can carry. The flyer handle is scope bound: it is
installed by construction and removed by destruction.
Extension points remain for later passes.