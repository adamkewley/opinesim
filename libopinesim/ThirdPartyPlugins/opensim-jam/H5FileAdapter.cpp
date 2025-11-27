/* -------------------------------------------------------------------------- *
 *                             H5FileAdapter.cpp                              *
 * -------------------------------------------------------------------------- *
 * Author(s): Colin Smith                                                     *
 *                                                                            *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may    *
 * not use this file except in compliance with the License. You may obtain a  *
 * copy of the License at http://www.apache.org/licenses/LICENSE-2.0.         *
 *                                                                            *
 * Unless required by applicable law or agreed to in writing, software        *
 * distributed under the License is distributed on an "AS IS" BASIS,          *
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   *
 * See the License for the specific language governing permissions and        *
 * limitations under the License.                                             *
 * -------------------------------------------------------------------------- */

#include "H5FileAdapter.h"

#include <ThirdPartyPlugins/opensim-jam/HelperFunctions.h>

#include <fstream>

using namespace OpenSim;

H5FileAdapter::H5FileAdapter()
{
    _time_is_empty = true;
}

H5FileAdapter* H5FileAdapter::clone() const
{
    return new H5FileAdapter{ *this };
}

void H5FileAdapter::open(const std::string& file_name)
{
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::close() {
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::createGroup(const std::string& group_name) {

    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::writeDataSet(const TimeSeriesTable& table, const std::string dataset_path)
{
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::writeDataSetVec3(const TimeSeriesTableVec3& table, const std::string dataset_path)
{
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::writeDataSetVector(const TimeSeriesTable& table, const std::string dataset_path)
{

    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };

}

void H5FileAdapter::writeStatesDataSet(const TimeSeriesTable& table) {
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::writeComponentGroupDataSet(std::string group_name,
    std::vector<std::string> names,
    std::vector<std::string> output_double_names,
    std::vector<SimTK::Matrix> output_double_values)
{
    createGroup(group_name);

    int i = 0;
    for (std::string comp_name : names) {
        std::string comp_group = group_name + "/" + comp_name;
        createGroup(comp_group);

        int j = 0;
        for (std::string data_label : output_double_names) {

            SimTK::Vector data = output_double_values[i](j);
            writeDataSetSimTKVector(data, comp_group + "/" + data_label);
            j++;
        }
        i++;
    }
}

void H5FileAdapter::writeComponentGroupDataSetVec3(std::string group_name,
    std::vector<std::string> names,
    std::vector<std::string> output_vec3_names,
    std::vector<SimTK::Matrix_<SimTK::Vec3>> output_vec3_values)
{
    createGroup(group_name);

    int i = 0;
    for (std::string comp_name : names) {
        std::string comp_group = group_name + "/" + comp_name;
        createGroup(comp_group);

        int j = 0;
        for (std::string data_label : output_vec3_names) {

            SimTK::Vector_<SimTK::Vec3> data = output_vec3_values[i](j);
            writeDataSetSimTKVectorVec3(data, comp_group + "/" + data_label);
            j++;
        }
        i++;
    }
}

void H5FileAdapter::writeComponentGroupDataSetVector(std::string group_name,
    std::vector<std::string> names,
    std::vector<std::string> output_vector_names,
    std::vector<std::vector<SimTK::Matrix>> output_vector_values)
{
    createGroup(group_name);

    int i = 0;
    for (std::string comp_name : names) {
        std::string comp_group = group_name + "/" + comp_name;
        createGroup(comp_group);

        int j = 0;
        for (std::string data_label : output_vector_names) {

            SimTK::Matrix data = output_vector_values[i][j];
            writeDataSetSimTKMatrix(data, comp_group + "/" + data_label);
            j++;
        }
        i++;
    }
}

void H5FileAdapter::writeDataSetSimTKVector(const SimTK::Vector& data_vector, const std::string dataset_path) {
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::writeDataSetSimTKVectorVec3(const SimTK::Vector_<SimTK::Vec3>& data_vector, const std::string dataset_path) {
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::writeDataSetSimTKMatrix(const SimTK::Matrix& data_matrix, const std::string dataset_path) {
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

void H5FileAdapter::writeDataSetSimTKMatrixColumns(const SimTK::Matrix& data, std::vector<std::string> column_dataset_paths) {

    for (int i = 0; i < data.ncol(); ++i) {
        std::string path = column_dataset_paths[i];

        SimTK::Vector data_vec(data.nrow());
        for (int j = 0; j < data.nrow(); ++j) {
            data_vec(j) = data(j, i);
        }
        writeDataSetSimTKVector(data_vec, path);
    }
}

void H5FileAdapter::writeDataSetSimTKMatrixVec3Columns(const SimTK::Matrix_<SimTK::Vec3>& data, std::vector<std::string> column_dataset_paths) {

    for (int i = 0; i < data.ncol(); ++i) {
        std::string path = column_dataset_paths[i];

        SimTK::Vector_<SimTK::Vec3> data_vec(data.nrow());
        for (int j = 0; j < data.nrow(); ++j) {
            data_vec(j) = data(j, i);
        }
        writeDataSetSimTKVectorVec3(data_vec, path);
    }
}

void H5FileAdapter::writeTimeDataSet(const Array<double>& time) {
    throw std::runtime_error{ "H5 file support was disabled (get it from: https://github.com/clnsmith/opensim-jam" };
}

H5FileAdapter::OutputTables H5FileAdapter::extendRead(const std::string& fileName) const
{
    OutputTables output_tables{};
    return output_tables;
}

void H5FileAdapter::extendWrite(const InputTables& tables, const std::string& fileName) const
{
}
