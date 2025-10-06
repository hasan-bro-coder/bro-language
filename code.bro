# Student Grade System Demo
# Showcasing variables, loops, functions, arrays, conditionals, and printing

var students = {"Alice", "Bob", "Charlie", "Diana", "Ethan"}
var grades = {{80, 90, 75, 88, 92,},{60, 65, 70, 58, 72,},{95, 100, 92, 97, 94,},{85, 83, 79, 88, 90,},{40, 50, 35, 45, 42,}}

# calculate average of an array
func average arr
  var sum = 0
  var i = 0
  loop i < [len arr]
    set sum = sum + arr[i]
    set i = i + 1
  end
  return sum / [len arr]
end

# determine grade from score
func grade avg
  if avg >= 90
    return "A"
  end
  if avg >= 80
    return "B"
  end
  if avg >= 70
    return "C"
  end
  if avg >= 60
    return "D"
  end
  return "F"
end

# main display loop
print "Student Grade Report"
print "--------------------"

var total_avg = 0
var pass_count = 0
var fail_count = 0

var i = 0
loop i < [len students]
  var name = students[i]
  var g = grades[i]

  var avg = [average g]
  var grade_letter = [grade avg]

  print "Name:", name
  print "Grades:", g[0], g[1], g[2], g[3], g[4]
  print "Average:", avg
  print "Grade:", grade_letter
  print "--------------------"

  set total_avg = total_avg + avg

  if grade_letter == "F"
    set fail_count = fail_count + 1
  end
  else
    set pass_count = pass_count + 1
  end

  set i = i + 1
end

var class_avg = total_avg / [len students]
print "Class average:", class_avg
print "Passed:", pass_count
print "Failed:", fail_count

# bonus: small math showcase
func factorial n
  if n <= 1
    return 1
  end
  return n * [factorial n - 1]
end

print "Factorial of 5:", [factorial 5]

# array and type test
var mixed = {"Hello", 42, true, null, {1,2,3}}
print "Type tests:"
var j = 0
loop j < [len mixed]
  print "Element", j, "is of type:", [type mixed[j]]
  set j = j + 1
end

print "Program finished successfully!"
