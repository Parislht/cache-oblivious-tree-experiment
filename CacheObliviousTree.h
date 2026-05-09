#pragma once

#include <vector>
#include <algorithm>
#include <set>
#include <ostream>

struct CompactNode {
    int data;
    int leftIdx;
    int rightIdx;

    CompactNode(int val = 0) : data(val), leftIdx(-1), rightIdx(-1) {}
};

class CacheObliviousTree {
private:
    std::vector<CompactNode> initialNodes;
    std::vector<CompactNode> layoutNodes;
    std::vector<int> nodeHeights;

    int initialRoot;
    int layoutRoot;

    int constructInitialBST(const std::vector<int>& sortedData, int l, int r) {
        if (l > r) return -1;

        int mid = l + (r - l) / 2;
        int currentId = (int)initialNodes.size();

        initialNodes.push_back(CompactNode(sortedData[mid]));

        initialNodes[currentId].leftIdx = constructInitialBST(sortedData, l, mid - 1);
        initialNodes[currentId].rightIdx = constructInitialBST(sortedData, mid + 1, r);

        return currentId;
    }

    int computeNodeHeights(int u) {
        if (u == -1) return 0;

        int hLeft = computeNodeHeights(initialNodes[u].leftIdx);
        int hRight = computeNodeHeights(initialNodes[u].rightIdx);

        nodeHeights[u] = 1 + std::max(hLeft, hRight);
        return nodeHeights[u];
    }

    void findSubtreeRoots(int u, int targetDepth, std::vector<int>& roots) const {
        if (u == -1) return;

        if (targetDepth == 0) {
            roots.push_back(u);
            return;
        }

        findSubtreeRoots(initialNodes[u].leftIdx, targetDepth - 1, roots);
        findSubtreeRoots(initialNodes[u].rightIdx, targetDepth - 1, roots);
    }

    void generateVEBSequence(int u, int currentH, std::vector<int>& sequence) const {
        if (u == -1 || currentH <= 0) return;

        currentH = std::min(currentH, nodeHeights[u]);

        if (currentH == 1) {
            sequence.push_back(u);
            return;
        }

        int topH = (currentH + 1) / 2;
        int bottomH = currentH - topH;

        generateVEBSequence(u, topH, sequence);

        std::vector<int> lowerRoots;
        findSubtreeRoots(u, topH, lowerRoots);

        for (int r : lowerRoots) {
            generateVEBSequence(r, bottomH, sequence);
        }
    }

    void applyVEBLayout() {
        if (initialRoot == -1) return;

        std::vector<int> vebOrder;
        generateVEBSequence(initialRoot, nodeHeights[initialRoot], vebOrder);

        std::vector<int> newPositions(initialNodes.size(), -1);
        for (int i = 0; i < (int)vebOrder.size(); i++) {
            newPositions[vebOrder[i]] = i;
        }

        layoutNodes.resize(vebOrder.size());
        for (int i = 0; i < (int)vebOrder.size(); i++) {
            int oldIdx = vebOrder[i];
            layoutNodes[i] = CompactNode(initialNodes[oldIdx].data);

            if (initialNodes[oldIdx].leftIdx != -1) {
                layoutNodes[i].leftIdx = newPositions[initialNodes[oldIdx].leftIdx];
            }
            if (initialNodes[oldIdx].rightIdx != -1) {
                layoutNodes[i].rightIdx = newPositions[initialNodes[oldIdx].rightIdx];
            }
        }

        layoutRoot = newPositions[initialRoot];
    }

public:
    CacheObliviousTree(std::vector<int> data) {
        initialRoot = -1;
        layoutRoot = -1;

        std::sort(data.begin(), data.end());
        data.erase(std::unique(data.begin(), data.end()), data.end());

        if (data.empty()) return;

        initialRoot = constructInitialBST(data, 0, (int)data.size() - 1);
        nodeHeights.assign(initialNodes.size(), 0);
        computeNodeHeights(initialRoot);

        applyVEBLayout();

        std::vector<CompactNode>().swap(initialNodes);
        std::vector<int>().swap(nodeHeights);
    }

    bool search(int target) const {
        int current = layoutRoot;

        while (current != -1) {
            if (target == layoutNodes[current].data) return true;

            if (target < layoutNodes[current].data)
                current = layoutNodes[current].leftIdx;
            else
                current = layoutNodes[current].rightIdx;
        }

        return false;
    }

    int totalElements() const {
        return (int)layoutNodes.size();
    }
};