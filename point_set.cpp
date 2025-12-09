#include <algorithm>
#include <cmath>
#include <print>
#include <vector>

#include "point_types.hpp"
#include "point_set.hpp"
#include "sub_tree.hpp"

void point_set::EMST(void)
    {
        CyA::arc_vector av;
        compute_arc_vector(av);

        forest st;

        for (const CyA::point &p : *this)
        {
            EMST::sub_tree s;
            s.add_point(p);

            st.push_back(s);
        }

        for (const CyA::weigthed_arc &a : av)
        {
            int i, j;CyA::tree emst_;
            find_incident_subtrees(st, a.second, i, j);

            if (i != j)
            {
                merge_subtrees(st, a.second, i, j);
            }
        }

        emst_ = st[0].get_arcs();
    }

void point_set::compute_arc_vector(CyA::arc_vector &av) const
    {
        av.clear();
 
        const int n = size();
 
        for (int i = 0; i < n - 1; ++i)
        {
            const CyA::point &p_i = (*this)[i];
 
            for (int j = i + 1; j < n; ++j)
            {
                const CyA::point &p_j = (*this)[j];
 
                const double dist = euclidean_distance(std::make_pair(p_i, p_j));
 
                av.push_back(std::make_pair(dist, std::make_pair(p_i, p_j)));
            }
        }
 
        std::sort(av.begin(), av.end());

        // Modificacion
        std::reverse(av.begin(), av.end());
    }


// PRÁCTICA

// forest -> std::vector<sub_tree>
void point_set::find_incident_subtrees(const forest& st, const CyA::arc &a, int& i, int& j) const {
    bool i_found = false, j_found = false;
    for (size_t k = 0; k < st.size(); k++) {
        if (i_found && j_found) return;
        if (st[k].contains(a.first)) {
            i = k;
            i_found = true;
        }
        if (st[k].contains(a.second)) {
            j = k;
            j_found = true;
        }
    }
}

void point_set::merge_subtrees(forest& st, const CyA::arc &a, int i, int j) {
    CyA::weigthed_arc arco_ponderado = {euclidean_distance(a), a};
    st[i].merge(st[j], arco_ponderado);
    st.erase(st.begin() + j);
}

double point_set::compute_cost(void) const {
    double cost = 0;
    for (size_t i = 0; i < emst_.size(); i++) {
        cost += euclidean_distance(emst_[i]);
    }   
    return cost;
}

double point_set::euclidean_distance(const CyA::arc& a) const {
    double x = std::pow(a.second.first - a.first.first, 2); // (x2 - x1)^2
    double y = std::pow(a.second.second - a.first.second, 2); // (y2 - y1)^2
    return std::sqrt(x + y);
}

void point_set::write(std::ostream &os) const {
    for (size_t i = 0; i < emst_.size(); i++) {
        os << "( " << emst_[i].first.first << ",  " << emst_[i].first.second
        << ")" << " -> ( " << emst_[i].second.first << ",  " <<  emst_[i].second.second
        << ")" << std::endl;
    }
    os << std::endl;
    os << compute_cost() << std::endl;
}

void point_set::write_tree(std::ostream &os) const {
    CyA::point_vector vec = get_points();
    os << "graph{\n" << std::endl;
    for (size_t i = 0; i < vec.size(); i++) {
        os << " " << i << " [pos = \" " << vec[i].first << ",  " << vec[i].second
            << "!\"]" << std::endl;
    }
    os << std::endl;
    for (size_t i = 0; i < emst_.size(); i++) {
        CyA::point punto1 = emst_[i].first;
        CyA::point punto2 = emst_[i].second;
        size_t indice1, indice2;
        for (size_t j = 0; j < vec.size(); j++) {
            if (vec[j] == punto1) {
                indice1 = j;
            }
            if (vec[j] == punto2) {
                indice2 = j;
            }
        }
        os << " " << indice1 << " -- " << indice2 << std::endl;
    }
    os << "}" << std::endl;
}
