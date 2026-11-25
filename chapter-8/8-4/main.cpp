// if you want to exchage the elements directly, a temporary vaariable is needed to hold the value of *beg, 
// and however the template parameter only gives us iterator type, so we need to find out the element tyoe
// for the variable.
// if we call function swap to do this job, the complier deduces the element type T from the arguments.
// this let us declare the temproary variables as T temp.
// we pass both elements by references so that the assignments update the original elements.