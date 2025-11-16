#!/usr/bin/env python
import os
import sys
import subprocess

# Check if godot-cpp/ exists
if not os.path.exists("godot-cpp"):
    print("Directory godot-cpp/ not found. Cloning repository...")
    result = subprocess.run(
        ["git", "clone", "-b", "4.5", "https://github.com/godotengine/godot-cpp.git"],
        check=True,
        # capture_output=True
    )
    if result.returncode != 0:
        print("Error: Cloning godot-cpp repository failed.")
        Exit(1)
    print("Finished cloning godot-cpp repository.")



env = SConscript("godot-cpp/SConstruct")
env.Append(CPPPATH=["src/"])
sources = Glob("src/*.cpp")

doc_data = env.GodotCPPDocData("gen/doc_data.gen.cpp", source=Glob("doc/classes/*.xml"))
sources.append(doc_data)

if env["platform"] == "macos":
    library = env.SharedLibrary(
        "project/addons/myplugin/bin/libmyplugin.{}.{}.framework/libnano.{}.{}".format(
            env["platform"], env["target"], env["platform"], env["target"]
        ),
        source=sources,
    )
elif env["platform"] == "ios":
    if env["ios_simulator"]:
        library = env.StaticLibrary(
            "project/addons/myplugin/bin/libmyplugin.{}.{}.simulator.a".format(env["platform"], env["target"]),
            source=sources,
        )
    else:
        library = env.StaticLibrary(
            "project/addons/myplugin/bin/libmyplugin.{}.{}.a".format(env["platform"], env["target"]),
            source=sources,
        )
else:
    library = env.SharedLibrary(
        "project/addons/myplugin/bin/libmyplugin{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
        source=sources,
    )

Default(library)


# Deploying the plugin
deploy_dir = "project/addons/myplugin"
bin_dir = deploy_dir + "/bin"

# Create bin directory if it doesn't exist
env.Execute(Mkdir(bin_dir))

# Copy the shared library to the bin directory
deploy_gdextension = env.Command(
    target = bin_dir + "/myplugin.gdextension",
    source = "myplugin.gdextension",
    action = Copy("$TARGET", "$SOURCE")
)

# Copy the README.md to the deploy directory
deploy_readme = env.Command(
    target = deploy_dir + "/README.md",
    source = "README.md",
    action = Copy("$TARGET", "$SOURCE")
)


Default(deploy_gdextension, deploy_readme)