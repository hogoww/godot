func test():
	# breaks each while in case of a test or compiler bug
	while false:
		print("Unreachable due to unsatisfiable literal condition")
		break

	while 1 == 0:
		print("Unreachable due to unsatisfiable literal constant folded condition")
		break

	const v = 0;
	while v == 1:
		print("Unreachable due to unsatisfiable const constant folded condition")
		break

	print("reached")
