func test():
	for x in []:
		print("Unreachable because of empty array")

	for x in {}:
		print("Unreachable because of empty dictionary")

	for x in range(0):
		print("Unreachable because of empty dictionary")

	print("reached")
