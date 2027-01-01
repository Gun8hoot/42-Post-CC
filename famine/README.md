<div align="center">
	<h1>Famine</h1>
	<it>Inject a string on any 32/64 bits ELF or PNG file</it>
	<br><br>
	<a href="#"><img src="https://img.shields.io/badge/status-work%20in%20progress-orange"></a>
	<a href="https://github.com/Gun8hoot/42-Post-CC/tree/main/famine"><img src="https://img.shields.io/badge/github-repo-blue?logo=github"></a>
</div>

__Famine__ is the **first project of the computer virus branch** of 42 school. In this project, our program should be able to inject a string on a binary. You have multiple methodes to achive the projet going from place the string outside of the ELF file structure at the bottom to place the string on a ELF section. We choose the second one.

Before searching for any file, the program will check is own environment to know if he is on a testing environment (like in a VM) or a real environment. To know this, the program will do a bunch `cpuid` CPU operation to determine if yes or not the program is on the VM.


<div align="center">
	<h2>Installation</h2>
</div>

1. Get the project from the repository
```sh
git clone https://github.com/Gun8hoot/42-Post-CC && cd 42-Post-CC/famine
```
2. Compile the project
```sh
make
```
3. Create a directory on the temporary file and place it the file where you want inject the signature
```sh
mkdir /tmp/test
# e.g
cp ./famine /tmp/test
```
4. Launch the program
```sh
./famine
```

<div align="center">
	<h2>Roadmap</h2>
</div>

- [x] CLI
- [X] Logging system
- [X] Crawl through every file
- [X] Infect ELF
	- [X] x86 (32 bits)
	- [X] x64 (64 bits)
- [ ] Infect PNG
- [ ] Detect and adapt the program behavior if the program is launch in a VM
- [ ] Pack the program using UPX
