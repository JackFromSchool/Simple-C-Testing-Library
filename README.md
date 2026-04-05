# Jack's Simple C Testing Library

This library is designed to be dropped in to various C projects and allow for
testing that is all performed in pure C. It works like this:

1. Point to the object files associated with your project.
2. Point to the include path used by your project
3. Start writing tests!

This library will strip out `main` from your project and plug in the testing
main. It then links with your project and uses some linker script magic to run
through all the tests you have registered. Just `cd` into this directory and run
`make`. Run the generated executable and all the test will be run.
