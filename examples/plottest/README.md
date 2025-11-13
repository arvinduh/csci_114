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

## matplotplusplus example for Windows and Visual Studio

First, download and install [GNUPlot](https://sourceforge.net/projects/gnuplot/files/gnuplot/6.0.3/)

- Download the `gp603-win64-mingw.exe` installer
- Run the installer. When it gets to the panel that lets you select the install options, make sure to select the option that installs gnuplot to your PATH environment variable

Next, we need to remove the `vcpkg` program that comes with Visual Studio

- Start Visual Studio. You can open an existing project or start without code
- From the `Tools` menu, select `Get Tools and Features`
- When that window opens, on the right-hand side, unselct the check box for `vcpkg`
- The button at the bottom should now read "Modify", click modify to remove `vcpkg`

Now, verify `vcpkg` is uninstalled

- Open a Windows CMD window or Powershell window and type `vcpkg`. The shell should say something about not being able to find the program.
  
Next, we install the stand-alone `vcpkg`

- Use Github Desktop to clone the `vcpkg` repository at https://github.com/microsoft/vcpkg.git
- Use the option inside Github Desktop to open a CMD Window or Powershell inside the repo
- In this shell window type `.\bootstrap-vcpkg.bat`
- Then type `.\vcpkg integrate install`
- Then finally type `.\vcpkg install matplotplusplus` (this might take awhile to run)

Now you should be able to compile and run the Visual Studio project in this example. If it works, you should get a plot window with a few lines/curves on it.




