func test():
	if false:
		print("Unreachable")
	if true:
		pass
	else:
		print("Unreachable")
	print("reached")
