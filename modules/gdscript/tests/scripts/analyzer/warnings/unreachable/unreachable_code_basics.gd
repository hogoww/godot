func test():
	for a in range(1):
		break
		print("Unreachable because break")

	for a in range(1):
		continue
		print("Unreachable because continue")

	return
	print("Unreachable because return")
