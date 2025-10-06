# print "hello world"

# var a = 10
# var b = 3
# print a + b
# print a - b
# print a * b
# print a / b
# print a % b



# var x = 5
# print x
# set x = x + 10
# print x



# var n = -5
# if n > 0
#   print "positive"
# end
# if n < 0
#   print "negative"
# end



# var a = 10
# if a > 5
#   if a < 15
#     print "a is between 5 and 15"
#   end
# end



# var i = 0
# loop i < 5
#   print i
#   set i = i + 1
# end



# var nums = {10, 20, 30, 40}
# print nums[0]
# print nums[3]



# var arr = {2, 4, 6, 8}
# var i = 0
# loop i < 4
#   print arr[i]
#   set i = i + 1
# end



# func add a,b
#   return a + b
# end
# print [add 5,7]



# func fact n
#   if n < 2
#     return 1
#   end
#   return n * [fact n - 1]
# end
# print [fact 6]



# var nested = {1, 2, {"x", "y", 3}}
# print nested[2][1]



# var data = {10, 20, 30, 60}
# var i = 0

# func square n
#   return n * n
# end

# loop i < 4
#   var val = data[i]
#   print "square of", val, "is", [square val]
#   set i = i + 1
# end




# var nums = {1, 2, 3, 4, 5}
# var i = 0
# var total = 0
#loop i < 5
#   set total = total + nums[i]
#   set i = i + 1
# end
# print "sum =", total




# var arr = {1,2,3}
# set arr[0] = 0
# print arr




# var arr = {9, 12, 7, 22, 15,32}
# var max = arr[0]
# var i = 1
# loop i < 6
#   if arr[i] > max
#     set max = arr[i]
#   end
#   set i = i + 1
# end
# print "max =", max





# var i = 1
# loop i <= 15
#   if i % 3 == 0
#     print "Fizz"
#   end
#   if i % 5 == 0
#     print "Buzz"
#   end
#     print i
#   set i = i + 1
# end




# var arr = {1, 2, 3, 4, 5}
# var i = 4
# loop i >= 0
#   print arr[i]
#   set i = i - 1
# end






# var x = 1
# loop x <= 5
#   var y = 1
#   loop y <= 5
#     print x, "*", y, "=", x * y
#     set y = y + 1
#   end
#   set x = x + 1
# end





# func double a
#   return a * a
# end

# var nums = {1, 2, 3, 4, 5}
# var i = 0

# loop i < 5
#   set nums[i] = [double nums[i]]
#   set i = i + 1
# end

# print nums[0], nums[1], nums[2], nums[3], nums[4]




# func abs n
#   if n < 0
#     return n * -1
#   end
#   return n
# end

# print [abs 10]
# print [abs -42]





# var arr = {1, 2, 1, 3, 1, 1, 1}
# var target = 1
# var count = 0
# var i = 0
# loop i < 7
#   if arr[i] == target
#     set count = count + 1
#   end
#   set i = i + 1
# end
# print "count =", count




# func range n
  var arr = {0, 0, 0, 0, 4} 
  var i = 0
  # loop i < 5
    set arr[8] = 3
    set i = i + 1
  # end
  # return arr
# end

# var r = [range 5]
print arr
print arr[0], arr[4]




#var arr = {1,2,3}
#var i = 0
#loop i < 3
#  print arr[i],i
#  set i = i + 1
#end
#func add a
#  return a + 1
#end
#print [add i]
#print "true"
#var t = {0 , 1 , 2 , {"1231","yoo"}}
#var e = t[0][0] + 1
#var i = 10
#print i
#var i = 0
#print i+2
#if i < 0
#  print "i is less then 0"
#end
