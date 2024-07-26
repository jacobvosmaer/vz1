test:
	ruby split.rb < test.syx | cmp test.txt -
