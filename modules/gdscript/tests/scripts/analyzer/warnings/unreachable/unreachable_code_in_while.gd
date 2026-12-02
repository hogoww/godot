func test():
	while false:
		print("Unreachable due to unsatisfiable literal condition")

	while 1 == 0:
		print("Unreachable due to unsatisfiable literal constant folded condition")

	print("reached")
