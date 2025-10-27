## matplotplusplus example for Xcode

This Xcode project will help you test your installation of Homebrew and matplotplusplus as discussed in lecture. 

First make sure you have installed [Homebrew](https://brew.sh) by following the instructions on the website, repeated here:

- Copy this line to your clipboard:

  ```/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"```

- Paste that line into a Terminal window. It will probably ask for your password once.

- After Homebrew installs run the following command `brew install matplotplusplus`

Then open up the project and change the derived data location:

- File-Project Settings: Derived Data to "Project relative Location"

You should now be able to build the Xcode project by selecting Product->Build from the menu. If this builds successfully, then you can test the executable:

- Copy the build folder path to the clipboard by selecting Product->Copy Build Folder Path
- Open a terminal and run `cd "/path/pasted/here"` (type `cd`, then the double quote, then paste the path, then the double quote)
- Run `cd Products/Debug` in the same terminal. Running `ls` should show the `plottest` executable
- Run `./plottest`
  - This should pop up an interactive plot window.

Check with Prof. Goodney in office hours or after class if this procedure does not work.

Windows/Visual Studio users: stay tuned.



