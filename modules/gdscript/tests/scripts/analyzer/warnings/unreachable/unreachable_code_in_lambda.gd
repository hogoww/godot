func test():
	# The unreachable warning should say it's in an anonymous lambda
	var lambda = func ():
		return
		print("Anonymous lambda unreachable")
	lambda.call()

	# The unreachable warning should say it's in my_lambda
	var named_lambda = func my_lambda():
		return
		print("Named lambda unreachable")
	named_lambda.call()

	print("reached")
