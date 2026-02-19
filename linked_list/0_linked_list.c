// | Type        | Pointers  | Traversal                   | Pros                   | Cons                   |
// | ----------- | --------- | --------------------------- | ---------------------- | ---------------------- |
// | SLL         | 1         | Forward                     | Simple, low memory     | No backward traversal  |
// | DLL         | 2         | Forward/Backward            | Easy deletion, reverse | More memory            |
// | CSLL        | 1         | Forward (circular)          | Round-robin tasks      | Infinite loops risk    |
// | CDLL        | 2         | Forward/Backward (circular) | Efficient rotation     | More complex           |
// | Skip List   | k         | Forward/Backward            | Fast search            | Extra memory per level |
// | Unrolled LL | 1 + array | Forward                     | Cache-friendly         | Complex insert/delete  |
// | XOR LL      | 1 (XOR)   | Forward/Backward            | Memory-efficient       | Complex, hard to debug |
