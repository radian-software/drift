**drift**: experiments in the rugged land of C++ game development.

(Note: heavily unfinished.)

## System dependencies

* [Git](https://git-scm.com/) (to obtain the code)
* [git-remote-hg](https://github.com/felipec/git-remote-hg) (to obtain
  the project dependencies)
* [Make](https://www.gnu.org/software/make/) (to build the project)
* [Zsh](http://www.zsh.org/) (to run the build scripts)

### Installation on macOS

Install the command-line tools:

    $ xcode-select --install

Install Homebrew:

    $ /usr/bin/ruby -e "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/master/install)"

Install an up-to-date version of Git:

    $ brew install git
    $ rehash

Install git-remote-hg:

    $ brew install git-remote-hg

Install an up-to-date version of Zsh:

    $ brew install zsh
    $ rehash

## Repository

Since the SDL submodules use the git-remote-hg protocol, you will need
to tell Git to allow use of this protocol. This can be done in your
global `~/.gitconfig`:

    $ git config --global protocol.hg.allow always

Alternatively, export an environment variable:

    $ export GIT_ALLOW_PROTOCOL=hg

Then you may clone the repository:

    $ git clone --recursive git@github.com:raxod502/drift.git

Alternatively, clone the repository nonrecursively first, set the
allowed protocol locally, and then clone submodules:

    $ git clone git@github.com:raxod502/drift.git
    $ cd drift
    $ git config protocol.hg.allow always
    $ git submodule update --init

## Build and run

First, you will need to build each of the SDL dependencies:

    $ make sdl
    $ make sdl-image
    $ make sdl-ttf

Note that the build system used by SDL is shockingly poorly designed,
so in the case of an error you might have to delete the entire
submodule and re-clone it. It's actually possible for a directory
identical to the upstream to fail to build under all circumstances, if
some mtimes have been changed by a checkout.

Then you can build and run the project:

    $ make

## Editor support

To generate a `.clang_complete` file for use with [Irony] or
[ClangComplete], run:

    $ make cdb

[clangcomplete]: https://github.com/Rip-Rip/clang_complete
[irony]: https://github.com/Sarcasm/irony-mode
