<div align="center">
	<h1>Famine</h1>
</div>
<it>Inject a string on a ELF32/64 and PNG file</it>

<div align="center">
	<img src="https://img.shields.io/badge/status-work%20in%20progress-orange">
	<a href="https://github.com/Gun8hoot/42-Post-CC/tree/main/famine"><img src="https://img.shields.io/badge/github-repo-blue?logo=github"></a>
</div>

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
