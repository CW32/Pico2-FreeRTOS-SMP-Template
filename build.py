"""
Name: Charles Waldron

Desc: Pull the Pico FreeRTOS SMP Template and create it with a project name
I put this together rather quickly so feel free to expand the build scripts.
"""

import argparse
import subprocess
import re

class MissingArguementError(Exception):
    pass


def replaceName(project_name: str) -> None:
    """Update the name in the CMakeLists.txt"""
    content = ""
    with open(f"{project_name}/CMakeLists.txt", "r") as f:
        content = f.read()

    updated_content = re.sub("<Project_Name>", project_name, content)

    with open(f"{project_name}/CMakeLists.txt", "w") as f:
        f.write(updated_content)


def cloneRepo(project_name: str) -> None:
    """Clone the project repo from github"""
    subprocess.run(
        f"git clone --recurse-submodules https://github.com/CW32/Pico2-FreeRTOS-SMP-Template.git {args.name}",
        shell=True)

    replaceName(project_name)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Build a template project")

    parser.add_argument("name", help="Name of your project")
    parser.add_argument("-f", "--full", help="Fully detach it from the original")
    parser.add_argument("-u", "--username", help="Your Github username")

    args = parser.parse_args()

    cloneRepo(args.name)

    if (args.full):
        if (args.username):
            subprocess.run("git remote rename origin template", shell=True)
            subprocess.run(f"git remote add origin https://github.com/{args.username}/{args.name}.git")
        else:
            raise MissingArguementError