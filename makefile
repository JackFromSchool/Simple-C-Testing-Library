NAME = test

BUILD_DIR = build

INCLUDES = .
OBJECTS =
TEST_FILES = $(wildcard tests/*.c)

CLEANED_OBJECTS = $(addprefix $(BUILD_DIR)/, $(addsuffix .o.clean, $(basename $(OBJECTS))))

$(BUILD_DIR)/%.o.clean: %.o
	strip -N main $< -o $@

all: $(CLEANED_OBJECTS)
	gcc -I $(INCLUDES) $(CLEANED_OBJECTS) ./jctest.c $(TEST_FILES) -T test_linker.ld -o $(NAME)
