The parser "engine" is just a namespace with one function:
    parseFile

Which returns a 2d vector containing the numbers in their appropriate order. 
There are no checks to see if the format is even correct, so just assume that inputs will only ever be in the given format for the assignment. Originally it was a class, but since classes probably shouldnt be holding anything stateful, then I just converted it to a namespace. In that case, just call the function, return your vector, and then plug it into kmeans.