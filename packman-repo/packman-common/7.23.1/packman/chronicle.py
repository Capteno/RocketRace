# Copyright 2020 NVIDIA CORPORATION

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import os


class Chronicle:
    def __init__(self):
        self.deps = {}

    def read(self, path: str):
        """
        Provide a path to the chronicle file, this is typically composed of
        chroniclePath + project file base name + platform + ".cvs"
        """
        with open(path) as in_file:
            while True:
                line = in_file.readline()
                if not line:
                    break
                dep, dep_path = line.split(",")
                self.deps[dep.strip()] = dep_path.strip()

    def write(self, path):
        """
        Provide a path to the chronicle file, this is typically composed of
        chroniclePath + project file base name + platform + ".cvs"
        """
        with open(path, "w") as out_file:
            for key, value in self.deps.items():
                out_file.write(f"{key}, {value}\n")

    def get_dependency_path(self, dependency_name: str) -> str:
        return self.deps.get(dependency_name, None)

    def set_dependency_path(self, dependency_name: str, path: str):
        self.deps[dependency_name] = path

    def get_num_dependencies(self) -> int:
        return len(self.deps)
