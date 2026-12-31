#!/bin/sh -

# Update the last copyright year in all the files under version control; to be
# run at the root of the repository, after changing the two years below.

old=2026
new=2027

files=`git grep -liIE "copyright.*[0-9]{4}-$old" -- ':!doc/slides/reveal'`

for file in $files; do
  echo "modifying $file"
  sed -i '' -E "/[Cc]opyright/s/([0-9]{4})-$old/\1-$new/" $file
done

# Then:
#   * extend the headers that only contain the old year ("(C) 2026")
#   * run api/gen.py
