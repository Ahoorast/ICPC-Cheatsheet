str = ""
str.find("substr") # -> indx
str.count("substr")
str.strip() # remove characters from beg and end

age = 10
txt = f"My name is John, I am {age}"
txt = "We are the so-called \"Vikings\" from the north."

vec = []
vec.sort()
v2 = vec.copy()
vec.count(10) # int
value = 10
vec.remove(value)
pos = -1
vec.pop(pos)
vec.insert(pos, value)
vec.index(value) # indx of value

tup = (1, 2, "asdf")
tup.index(value)
tup.count(value)

st = {"apple", "banana", "cherry", 2}
print("banana" in st)
st.add(2)
st.copy()
st.remove(2)
otherst = {"apple"}
st.intersection(otherst) # returns interseciton of sets
st.union(otherst)
d = st ^ otherst # symetric difference

thisdict = {
  "brand": "Ford",
  "model": "Mustang",
  "year": 1964
}
for x in thisdict.values():
  print(x)
for x in thisdict.keys():
  print(x)
for k, v in thisdict.items():
  print(k, v)

import datetime

x = datetime.datetime(2020, 5, 17)

import math
math.sqrt(x) math.floor(x), math.ceil(x), math.pi
